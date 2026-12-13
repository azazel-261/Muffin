#ifndef MUFFIN_CONTEXT_H
#define MUFFIN_CONTEXT_H

#include "dynarray.h"

typedef enum {
    NONE = 0,
    MAIN_MENU_CONTEXT,
    PATH_MENU_CONTEXT
} ExtraContextType;

typedef union {
    struct MainMenuContext *mm_ctx;
    struct PathMenuContext *pm_ctx;
} ExtraContextPtr;

typedef struct {
    ExtraContextType type;
    ExtraContextPtr ptr;
} ExtraAppContext;

typedef struct AppContext {
    void (*interactionHandler)(int, struct AppContext *);
    void (*uiDrawer)(struct AppContext *);

    // Array of stringViews
    Array *markedForCopy;
    // Array of stringViews
    Array *markedForCut;

    ExtraAppContext extraContext;

    int running;
} AppContext;

AppContext *context_init();
void context_free(AppContext *ctx);

void extra_context_clear(ExtraAppContext *e_ctx);

#endif
