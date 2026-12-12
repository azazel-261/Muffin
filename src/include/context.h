#ifndef MUFFIN_CONTEXT_H
#define MUFFIN_CONTEXT_H

#include "dynarray.h"
#include "stringview.h"

typedef struct AppContext {
    StringView *currentDir;
    // Array of stringViews
    Array *currentDirContent;

    // Array of stringViews
    Array *markedForCopy;
    // Array of stringViews
    Array *markedForCut;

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
