#ifndef MUFFIN_MAIN_MENU_H
#define MUFFIN_MAIN_MENU_H

#include "stringview.h"
#include "dynarray.h"
#include "context.h"

typedef struct MainMenuContext {
    StringView *currentDir;
    // Array of stringViews
    Array *currentDirContent;

    StringView *markedForDeletion;

    int selectionIndex;
    int scrollOffset;
} MainMenuContext;

MainMenuContext *mm_context_init();
void mm_context_free(MainMenuContext *ctx);

void main_menu_draw(AppContext *ctx);
void main_menu_handle_interaction(int input, AppContext *ctx);

#endif
