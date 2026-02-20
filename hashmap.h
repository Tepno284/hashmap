#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>

typedef struct Node Node;

typedef struct {
    Node **buckets;
    size_t capacity;
    size_t size;
} HashMap;

HashMap *hm_create(size_t capacity);
void     hm_put(HashMap *hm, const char *key, int value);
int      hm_get(HashMap *hm, const char *key, int *found);
void     hm_remove(HashMap *hm, const char *key);
void     hm_free(HashMap *hm);

#endif
