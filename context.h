#ifndef MUFFIN_CONTEXT_H
#define MUFFIN_CONTEXT_H

#include "stringview.h"
#include "dynarray.h"

typedef struct AppContext {
    StringView *currentDir;
    Array *currentDirContent;

    void (*interactionHandler)(int, struct AppContext *);
    void (*uiDrawer)(struct AppContext *);

    void *extraContext;

    int selectionIndex;
    int scrollOffset;

    int running;
} AppContext;

AppContext *context_init();
void context_free(AppContext *ctx);

#endif
