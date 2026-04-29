#include <stdbool.h>
#include <stdio.h>
#include "../yaht.h"

typedef const char* str;
YAHT_DEF_TYPE(int,str), myTable;
YAHT_DEF_FUNCTIONS(int,str)

int64_t hash(int key){
    return (int64_t)key;
}

int eq(int a, int b){
    return a - b;
}

void createTable(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);
    printf("%p, %p, %p\n", table.hash_fun, table.eq_fun, &table.base);
    YAHT_FREE(int,str)(&table);
}

void insertTable(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);
    YAHT_ASSIGN(int,str)(&table, 1, "Hello");
    YAHT_ASSIGN(int,str)(&table, 2, "World");
    YAHT_ASSIGN(int,str)(&table, 3, "Good");
    YAHT_ASSIGN(int,str)(&table, 5, "Bye");

    /*
    for(int i = 0; i < table.capacity; i++){
        printf("%d: ", i);
        if(table.base[i] != NULL){
            //try to dereference the entry
            struct YAHT_ENTRY(int,str)* entry = table.base[i];
            while(entry != NULL){
                printf("(%d, %s) ", entry->key, entry->value);
                entry = entry->next;
            }
        }
        printf("\n");
    }
    */
    // Should be 4
    printf("Item count: %d (Should be 4)\n", table.count);

    YAHT_FREE(int,str)(&table);
}

void fillTable(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);
    printf("Initial capacity: %d\n", table.capacity);
    YAHT_ASSIGN(int,str)(&table, 1, "Hello");
    YAHT_ASSIGN(int,str)(&table, 2, "World");
    YAHT_ASSIGN(int,str)(&table, 3, "Good");
    YAHT_ASSIGN(int,str)(&table, 5, "Bye");
    YAHT_ASSIGN(int,str)(&table, 7, "Foo");
    YAHT_ASSIGN(int,str)(&table, 10, "Bar");
    YAHT_ASSIGN(int,str)(&table, 20, "Poggers");
    YAHT_ASSIGN(int,str)(&table, 100, "Pingu");

    /*
    for(int i = 0; i < table.capacity; i++){
        printf("%d: ", i);
        if(table.base[i] != NULL){
            //try to dereference the entry
            struct YAHT_ENTRY(int,str)* entry = table.base[i];
            while(entry != NULL){
                printf("(%d, %s) ", entry->key, entry->value);
                entry = entry->next;
            }
        }
        printf("\n");
    }
    */
    printf("Final capacity: %d (Should be higher)\n", table.capacity);

    YAHT_FREE(int,str)(&table);
}

void overwriteSameKey(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);

    YAHT_ASSIGN(int,str)(&table, 1, "Hello");
    YAHT_ASSIGN(int,str)(&table, 1, "World");
    
    printf("Item count: %d (Should be 1)\n", table.count);

    YAHT_FREE(int,str)(&table);
}

void removeFromKey(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);

    YAHT_ASSIGN(int,str)(&table, 1, "Hello");

    str testing = YAHT_REMOVE(int,str)(&table, 1, "Nothing found");
    printf("Removed string: %s (Should be \"Hello\")\n", testing);
    printf("Item count: %d (Should be 0)\n", table.count);

    YAHT_FREE(int,str)(&table);
}

void getFromKey(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);

    YAHT_ASSIGN(int,str)(&table, 1, "Hello");

    str testing = YAHT_GET(int,str)(&table, 1, "Nothing found");
    printf("Get string: %s (Should be \"Hello\") \n", testing);
    str trueNegative = YAHT_GET(int,str)(&table, 2, NULL);
    printf("Get string: %s (Should be NULL) \n", trueNegative);
    printf("Item count: %d (Should be 1)\n", table.count);

    YAHT_FREE(int,str)(&table);
}

void containsKey(){
    myTable table = YAHT_CREATE(int,str)(hash, eq);

    YAHT_ASSIGN(int,str)(&table, 100, "Hello");

    bool testing = YAHT_CONTAINS(int,str)(&table, 100);
    printf("Contains key 100: %d (Should be 1) \n", testing);
    bool testing2 = YAHT_CONTAINS(int,str)(&table, 2);
    printf("Contains key 2: %d (Should be 0) \n", testing2);

    YAHT_FREE(int,str)(&table);
}

int main (int argc, char** argv) {
    puts("---");
    createTable();
    puts("---");
    insertTable();
    puts("---");
    fillTable();
    puts("---");
    overwriteSameKey();
    puts("---");
    removeFromKey();
    puts("---");
    getFromKey();
    puts("---");
    containsKey();
    puts("---");
}
