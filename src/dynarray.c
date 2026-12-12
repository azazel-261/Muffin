#include "include/dynarray.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/stringview.h"

Array *array_create(size_t item_size, size_t capacity) {
    Array *array = malloc(sizeof(Array));

    array -> count = 0;
    array -> capacity = capacity;
    array -> item_size = item_size;

    array -> items = malloc(item_size * capacity * sizeof(char));

    return array;
}

void array_free(Array *array) {
    if (!array) return;

    if (array -> items) free(array -> items);
    free(array);
}

void array_expand(Array *array, size_t space) {
    if (!array || !space) return;

    void *items_new = realloc(array -> items, (array -> capacity + space) * array -> item_size * sizeof(char));
    if (items_new) {
        array -> items = items_new;
        array -> capacity += space;
    }
}

void *array_get_element(Array *array, int index) {
    if (!array) return NULL;
    if (index >= array -> count) return NULL;

    void *addr = (char *)array -> items + index * array -> item_size * sizeof(char);

    return addr;
}

void array_push_element(Array *array, const void *value) {
    if (!array || !value) return;

    if (array -> count >= array -> capacity) {
        array_expand(array, array -> count - array -> capacity + 5);
    }

    void *ptr = (char *)array -> items + array -> count * array -> item_size * sizeof(char);
    memcpy(ptr, value, array -> item_size * sizeof(char));
    array -> count++;
}

void array_pop_element(Array *array) {
    if (!array || !array -> count) return;
    array -> count--;
}

void array_insert_element(Array *array, const void *value, int index) {
    if (!array || !value) return;
    if (array -> count < index) {
        index = (int)array -> count;
    }
    if (index < 0) {
        index = 0;
    }

    if (array -> count >= array -> capacity) {
        array_expand(array, array -> count - array -> capacity + 5);
    }

    memmove((char *)array -> items + (index + 1) * array -> item_size,
        (char *)array -> items + index * array -> item_size,
        (array -> count - index) * array -> item_size);
    memcpy((char *)array -> items + index * array -> item_size, value, array -> item_size);
    array -> count++;
}
