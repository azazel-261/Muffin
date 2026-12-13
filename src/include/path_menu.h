#ifndef MUFFIN_PATH_MENU_H
#define MUFFIN_PATH_MENU_H

#include "dynarray.h"
#include "context.h"

typedef struct PathMenuContext {
    // Array of chars for being able to enter the path
    Array *path;
} PathMenuContext;

PathMenuContext *pm_context_init();
void pm_context_free(PathMenuContext *ctx);

void path_menu_handle_interaction(int input, AppContext *ctx);
void path_menu_draw(AppContext *ctx);

#endif //MUFFIN_PATH_MENU_H
