#include "ui.h"
#include "stringview.h"

#include <ncurses.h>
#include <stdlib.h>

#include "dynarray.h"
#include "files.h"

void redraw_app(const AppContext *context) {
    erase();

    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    mvprintw(1, 1, ""SV_FMT"", SV_ARGS(context -> currentDir));

    int x, y;
    getmaxyx(stdscr, y, x);

    mvwhline(stdscr, 2, 1, '-', x - 2);

    Array *items = context -> currentDirContent;

    for (int i = 0; i < items -> count && i + 4 < y; ++i) {
        StringView *dir_sv = *(StringView **)array_get_element(items, i);
        char *dir_str = sv_to_c_str(dir_sv);
        mvprintw(i + 3, 1, dir_str);
        free(dir_str);
    }
}

void handle_interaction(int input, AppContext *ctx) {
    if (!ctx) {
        printf("FATAL: application context is lost\n");
        exit(-1);
    }
    if (input == KEY_UP) {
        if (!ctx -> currentDirContent -> count) return;
        ctx -> selectionIndex -= 1;
        ctx -> selectionIndex %= (int)ctx -> currentDirContent -> count;
    }
    else if (input == KEY_DOWN) {
        if (!ctx -> currentDirContent -> count) return;
        ctx -> selectionIndex += 1;
        ctx -> selectionIndex %= (int)ctx -> currentDirContent -> count;
    }
    else if (input == KEY_LEFT || input == 'a') {
        go_to_parent(ctx);
    }
    else if (input == KEY_RIGHT) {
        if (!ctx -> currentDirContent -> count) return;
    }
    else if (input == 'q') {
        ctx -> running = 0;
    }
}
