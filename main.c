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
    keypad(stdscr, 1);

    while (ctx -> running) {
        redraw_app(ctx);
        int input = wgetch(stdscr);
        handle_interaction(input, ctx);
    }

    clear();
    context_free(ctx);
    return 0;
}
