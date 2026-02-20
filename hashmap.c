#include "hashmap.h"

#include <stdlib.h>
#include <string.h>

struct Node {
    char *key;
    int value;
    struct Node *next;
};

// strdup is POSIX, not C11
static char *dup_str(const char *s)
{
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (copy)
        memcpy(copy, s, len);
    return copy;
}

static size_t djb2(const char *key)
{
    size_t hash = 5381;
    int c;
    while ((c = (unsigned char)*key++))
        hash = ((hash << 5) + hash) + (size_t)c;
    return hash;
}

static size_t bucket_index(const HashMap *hm, const char *key)
{
    return djb2(key) % hm->capacity;
}

// returns matching node, sets prev_out to the node before it if provided
static Node *find_node(Node *head, const char *key, Node **prev_out)
{
    Node *prev = NULL;
    Node *cur = head;
    while (cur) {
        if (strcmp(cur->key, key) == 0) {
            if (prev_out)
                *prev_out = prev;
            return cur;
        }
        prev = cur;
        cur = cur->next;
    }
    return NULL;
}

HashMap *hm_create(size_t capacity)
{
    if (capacity == 0)
        return NULL;

    HashMap *hm = malloc(sizeof(HashMap));
    if (!hm)
        return NULL;

    hm->buckets = calloc(capacity, sizeof(Node *));
    if (!hm->buckets) {
        free(hm);
        return NULL;
    }

    hm->capacity = capacity;
    hm->size = 0;
    return hm;
}

void hm_put(HashMap *hm, const char *key, int value)
{
    size_t idx = bucket_index(hm, key);
    Node *existing = find_node(hm->buckets[idx], key, NULL);

    if (existing) {
        existing->value = value;
        return;
    }

    Node *node = malloc(sizeof(Node));
    if (!node)
        return;

    node->key = dup_str(key);
    if (!node->key) {
        free(node);
        return;
    }

    node->value = value;
    node->next = hm->buckets[idx];
    hm->buckets[idx] = node;
    hm->size++;
}

int hm_get(HashMap *hm, const char *key, int *found)
{
    size_t idx = bucket_index(hm, key);
    Node *node = find_node(hm->buckets[idx], key, NULL);

    if (node) {
        if (found) *found = 1;
        return node->value;
    }

    if (found) *found = 0;
    return 0;
}

void hm_remove(HashMap *hm, const char *key)
{
    size_t idx = bucket_index(hm, key);
    Node *prev = NULL;
    Node *node = find_node(hm->buckets[idx], key, &prev);

    if (!node)
        return;

    if (prev)
        prev->next = node->next;
    else
        hm->buckets[idx] = node->next;

    free(node->key);
    free(node);
    hm->size--;
}

void hm_free(HashMap *hm)
{
    if (!hm)
        return;

    for (size_t i = 0; i < hm->capacity; i++) {
        Node *cur = hm->buckets[i];
        while (cur) {
            Node *next = cur->next;
            free(cur->key);
            free(cur);
            cur = next;
        }
    }

    free(hm->buckets);
    free(hm);
}
