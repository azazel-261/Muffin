#include <ncurses.h>
#include <stdlib.h>

#include "context.h"
#include "stringview.h"
#include "ui.h"
#include "dynarray.h"
#include "files.h"

int main() {
    AppContext *ctx = context_init();

    initscr();
    noecho();
    start_color();
    use_default_colors();
    keypad(stdscr, 1);

    // Selection
    init_pair(1, COLOR_BLACK, COLOR_WHITE);

    while (ctx -> running) {
        redraw_app(ctx);
        int input = wgetch(stdscr);
        handle_interaction(input, ctx);
    }

    clear();
    context_free(ctx);
    return 0;
}
