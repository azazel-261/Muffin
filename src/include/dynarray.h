#ifndef MUFFIN_DYNARRAY_H
#define MUFFIN_DYNARRAY_H

#include <stddef.h>

typedef struct {
    void* items;
    size_t count;
    size_t capacity;
    size_t item_size;
} Array;

Array *array_create(size_t item_size, size_t capacity);
void array_free(Array *array);

void array_expand(Array *array, size_t space);

void *array_get_element(Array *array, int index);
void array_push_element(Array *array, const void *value);
void array_insert_element(Array *array, const void *value, int index);
void array_pop_element(Array *array);

#endif
