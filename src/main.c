#include <ncurses.h>
#include <stdlib.h>

#include "include/context.h"
#include "include/files.h"
#include "include/main_menu.h"
#include "include/stringview.h"
#include "include/help_menu.h"

int main() {
    AppContext *ctx = context_init();

    ctx -> uiDrawer = main_menu_draw;
    ctx -> interactionHandler = main_menu_handle_interaction;

    ctx -> extraContext.type = MAIN_MENU_CONTEXT;
    ctx -> extraContext.ptr.mm_ctx = mm_context_init();

    char *path = getenv("HOME");
    if (!path) {
        path = "/";
    }

    ctx -> extraContext.ptr.mm_ctx -> currentDir = sv_from_c_str(path);
    ctx -> extraContext.ptr.mm_ctx -> currentDirContent = list_directory_content(ctx -> extraContext.ptr.mm_ctx -> currentDir);

    initscr();
    noecho();
    start_color();
    use_default_colors();
    keypad(stdscr, 1);
    curs_set(0);

    // Selection
    init_pair(1, COLOR_BLACK, COLOR_WHITE);
    // Green for highlighting directories
    init_pair(2, COLOR_GREEN, -1);

    while (ctx -> running) {
        erase();
        ctx -> uiDrawer(ctx);
        int input = getch();
        ctx -> interactionHandler(input, ctx);
    }

    clear();
    context_free(ctx);
    return 0;
}
