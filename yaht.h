#ifndef YAHT_H
#define YAHT_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define YAHT_TYPE(K,V) YAHT_dict_##K##_##V

#define YAHT_HASH_FUN(K) YAHT_hash_##K
#define YAHT_EQ_FUN(K) YAHT_eq_##K

#define YAHT_ENTRY(K,V) YAHT_pair_##K##_##V
#define YAHT_ENTRY_PTR(K,V) YAHT_pair_##K##_##V##_ptr

#define YAHT_DEF_TYPE(K,V) \
    typedef struct YAHT_ENTRY(K,V){ \
        K key; \
        V value; \
        struct YAHT_ENTRY(K,V)* next; \
    } *YAHT_ENTRY_PTR(K,V); \
    typedef int64_t (*YAHT_HASH_FUN(K))(K elm); \
    typedef int (*YAHT_EQ_FUN(K))(K a, K b); \
    typedef struct { \
        unsigned int count; \
        unsigned int capacity; \
        YAHT_ENTRY_PTR(K,V)* base; \
        YAHT_HASH_FUN(K) hash_fun; \
        YAHT_EQ_FUN(K) eq_fun; \
    } YAHT_TYPE(K,V) \

// === declaration of functions ===

#define YAHT_CREATE(K,V) YAHT_create_##K##_##V
#define _YAHT_DEC_CREATE(K,V) YAHT_TYPE(K,V) YAHT_CREATE(K,V) (YAHT_HASH_FUN(K) hash_fun, YAHT_EQ_FUN(K) eq_fun)

#define YAHT_ASSIGN(K,V) YAHT_insert_##K##_##V
#define _YAHT_DEC_ASSIGN(K,V) void YAHT_ASSIGN(K,V)(YAHT_TYPE(K,V)* table, K key, V value)

#define YAHT_REMOVE(K,V) YAHT_remove_##K##_##V
#define _YAHT_DEC_REMOVE(K,V) V YAHT_REMOVE(K,V)(YAHT_TYPE(K,V)* table, K key, V notFound)

#define YAHT_GET(K,V) YAHT_get_##K##_##V
#define _YAHT_DEC_GET(K,V) V YAHT_GET(K,V)(YAHT_TYPE(K,V)* table, K key, V notFound)

#define YAHT_CONTAINS(K,V) YAHT_contains_##K##_##V
#define _YAHT_DEC_CONTAINS(K,V) bool YAHT_CONTAINS(K,V) (YAHT_TYPE(K,V)* table, K key)

#define YAHT_FREE(K,V) YAHT_free_##K##_##V
#define _YAHT_DEC_FREE(K,V) void YAHT_FREE(K,V) (YAHT_TYPE(K,V)* table)

// private
#define _YAHT_REHASH(K,V) _YAHT_rehash_##K##_##V
#define _YAHT_DEC_REHASH(K,V) void _YAHT_REHASH(K,V) (YAHT_TYPE(K,V)* table, unsigned int newCapacity)

// === definition of functions
#define YAHT_FOREACH_LL(K,V, entryName, initial) \
    for(YAHT_ENTRY_PTR(K,V) entryName = initial; entryName != NULL; entryName = entryName->next)

#define _YAHT_DEF_CREATE(K,V) _YAHT_DEC_CREATE(K,V) { \
    YAHT_TYPE(K,V) result = {}; \
    result.hash_fun = hash_fun; \
    result.eq_fun = eq_fun; \
    result.count = 0; \
    result.capacity = 8; \
    result.base = calloc(result.capacity, sizeof(YAHT_ENTRY_PTR(K,V))); \
    return result; \
}


#define _YAHT_DEF_ASSIGN(K,V) _YAHT_DEC_ASSIGN(K,V) { \
    if(table->hash_fun != NULL && table->eq_fun != NULL && table->base != NULL) { \
        if(table->count > table->capacity / 2){ \
            _YAHT_REHASH(K,V)(table, table->capacity * 2); \
        }\
        int64_t hash = table->hash_fun(key) % table->capacity; \
        /* check if there's an item already with that key */ \
        YAHT_FOREACH_LL(K, V, entry, table->base[hash]){\
            if(table->eq_fun(entry->key, key) == 0) { \
                /* We found the key already in the table */ \
                entry->value = value; \
                return; \
            } \
        } \
        YAHT_ENTRY_PTR(K,V) newEntry = malloc(sizeof(YAHT_ENTRY_PTR(K,V))); \
        newEntry->key = key; \
        newEntry->value = value; \
        newEntry->next = table->base[hash]; \
        table->base[hash] = newEntry; \
        table->count++;\
    }\
}

#define _YAHT_DEF_REMOVE(K,V) _YAHT_DEC_REMOVE(K,V) {\
    if(table->hash_fun != NULL && table->eq_fun != NULL && table->base != NULL) { \
        if(table->count < table->capacity / 4){ \
            _YAHT_REHASH(K,V)(table, table->capacity / 2); \
        }\
        int64_t hash = table->hash_fun(key) % table->capacity; \
        YAHT_ENTRY_PTR(K,V) previous = NULL; \
        YAHT_FOREACH_LL(K, V, entry, table->base[hash]){ \
            if(table->eq_fun(entry->key, key) == 0){ \
                /* We found the entry, and we have to remove it */ \
                V result = entry->value; \
                if(previous != NULL) { \
                    previous->next = entry->next; \
                } else { \
                    table->base[hash] = entry->next; \
                } \
                free(entry); \
                table->count--; \
                return result; \
            } \
            previous = entry; \
        } \
    } \
    return notFound; \
}

#define _YAHT_DEF_GET(K,V) _YAHT_DEC_GET(K,V) { \
    if(table->hash_fun != NULL && table->eq_fun != NULL && table->base != NULL) { \
        int64_t hash = table->hash_fun(key) % table->capacity; \
        YAHT_FOREACH_LL(K, V, entry, table->base[hash]){ \
            if(table->eq_fun(entry->key, key) == 0){ \
                return entry->value; \
            } \
        } \
    } \
    return notFound; \
}

#define _YAHT_DEF_CONTAINS(K,V) _YAHT_DEC_CONTAINS(K,V) { \
    if(table->hash_fun != NULL && table->eq_fun != NULL && table->base != NULL) { \
        int64_t hash = table->hash_fun(key) % table->capacity; \
        YAHT_FOREACH_LL(K, V, entry, table->base[hash]){ \
            if(table->eq_fun(entry->key, key) == 0){ \
                return true; \
            } \
        } \
    } \
    return false; \
}

#define _YAHT_DEF_FREE(K,V) _YAHT_DEC_FREE(K,V) { \
    if(table->base != NULL){ \
        for(unsigned int i = 0; i < table->capacity; i++){ \
            YAHT_ENTRY_PTR(K,V) entry = table->base[i]; \
            while(entry != NULL){ \
                YAHT_ENTRY_PTR(K,V) next = entry->next; \
                free(entry); \
                entry = next; \
            } \
        } \
        free(table->base); \
    } \
}

//private
#define _YAHT_DEF_REHASH(K,V) _YAHT_DEC_REHASH(K,V) {\
    YAHT_ENTRY_PTR(K,V)* newBase = calloc(newCapacity, sizeof(YAHT_ENTRY_PTR(K,V))); \
    for(int i = 0; i < table->capacity; i++){ \
        YAHT_ENTRY_PTR(K,V) entry = table->base[i]; \
        while(entry != NULL){ \
            YAHT_ENTRY_PTR(K,V) newEntry = malloc(sizeof(YAHT_ENTRY_PTR(K,V))); \
            newEntry->key = entry->key; \
            newEntry->value = entry->value; \
            int64_t hash = table->hash_fun(entry->key) % newCapacity; \
            newEntry->next = newBase[hash]; \
            newBase[hash] = newEntry; \
            entry = entry->next; \
        } \
    } \
    YAHT_FREE(K,V)(table); \
    table->capacity = newCapacity; \
    table->base = newBase; \
}

// === meta functions
#define YAHT_DEC_FUNCTIONS(K,V) \
    _YAHT_DEC_CREATE(K,V); \
    _YAHT_DEC_FREE(K,V); \
    _YAHT_DEC_REHASH(K,V); \
    _YAHT_DEC_ASSIGN(K,V); \
    _YAHT_DEC_REMOVE(K,V); \
    _YAHT_DEC_GET(K,V); \
    _YAHT_DEC_CONTAINS(K,V); 

#define YAHT_DEF_FUNCTIONS(K,V)\
    _YAHT_DEF_CREATE(K,V) \
    _YAHT_DEF_FREE(K,V) \
    _YAHT_DEF_REHASH(K,V) \
    _YAHT_DEF_ASSIGN(K,V) \
    _YAHT_DEF_REMOVE(K,V) \
    _YAHT_DEF_GET(K,V) \
    _YAHT_DEF_CONTAINS(K,V) \


#endif
