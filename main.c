#include <ncurses.h>

#include "context.h"
#include "main_menu.h"

int main() {
    AppContext *ctx = context_init();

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
        int input = wgetch(stdscr);
        ctx -> interactionHandler(input, ctx);
    }

    clear();
    context_free(ctx);
    return 0;
}
