#include "hashmap.h"

#include <stdio.h>

int main(void)
{
    HashMap *hm = hm_create(16);
    if (!hm) {
        fprintf(stderr, "failed to create hashmap\n");
        return 1;
    }

    hm_put(hm, "apples", 10);
    hm_put(hm, "bananas", 3);
    hm_put(hm, "oranges", 7);

    int found;
    int val;

    val = hm_get(hm, "bananas", &found);
    printf("bananas: %d (found=%d)\n", val, found);

    val = hm_get(hm, "grapes", &found);
    printf("grapes:  %d (found=%d)\n", val, found);

    hm_put(hm, "apples", 99);
    val = hm_get(hm, "apples", &found);
    printf("apples after update: %d (found=%d)\n", val, found);

    hm_remove(hm, "oranges");
    val = hm_get(hm, "oranges", &found);
    printf("oranges after remove: %d (found=%d)\n", val, found);

    printf("size: %zu\n", hm->size);

    hm_free(hm);
    return 0;
}
