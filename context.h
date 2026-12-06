#ifndef MUFFIN_CONTEXT_H
#define MUFFIN_CONTEXT_H

#include "stringview.h"
#include "dynarray.h"

typedef struct {
    StringView *currentDir;
    Array *currentDirContent;

    int selectionIndex;
    int scrollOffset;

    int running;
} AppContext;

AppContext *context_init();
void context_free(AppContext *ctx);

#endif
