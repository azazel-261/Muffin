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

    if (items) {
        for (int i = 0; i < items -> count && i + 4 < y; ++i) {

            StringView *dir_sv = *(StringView **)array_get_element(items, i);
            char *dir_str = sv_to_c_str(dir_sv);
            if (i == context -> selectionIndex) {
                mvprintw(i+3, 1, ">");
                mvprintw(i + 3, 3, dir_str);
            }
            else mvprintw(i + 3, 1, dir_str);
            free(dir_str);
        }
    } else {
        mvprintw(3, 1, "Failed to open directory");
    }
}

static void go_to_parent(AppContext *ctx) {
    StringView *parent = get_parent_dir(ctx -> currentDir);
    sv_free(ctx -> currentDir);
    ctx -> currentDir = parent;

    for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
        sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
    }
    array_free(ctx -> currentDirContent);

    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
    ctx -> selectionIndex = 0;
}

static void go_to_subdirectory(AppContext *ctx, StringView *dir) {
    StringView *child = append_to_path(ctx -> currentDir, dir);
    if (is_directory(child)) {
        sv_free(ctx -> currentDir);
        ctx -> currentDir = child;
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);

        ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
        ctx -> selectionIndex = 0;
        return;
    }
    sv_free(child);
}

void handle_interaction(int input, AppContext *ctx) {
    if (!ctx) {
        printf("FATAL: application context is lost\n");
        exit(-1);
    }
    if (input == KEY_UP || input == 'k') {
        if (!ctx -> currentDirContent || !ctx -> currentDirContent -> count) return;
        ctx -> selectionIndex -= 1;
        ctx -> selectionIndex %= (int)ctx -> currentDirContent -> count;
    }
    else if (input == KEY_DOWN || input == 'j') {
        if (!ctx -> currentDirContent || !ctx -> currentDirContent -> count) return;
        ctx -> selectionIndex += 1;
        ctx -> selectionIndex %= (int)ctx -> currentDirContent -> count;
    }
    else if (input == KEY_LEFT || input == 'h') {
        go_to_parent(ctx);
    }
    else if (input == KEY_RIGHT || input == 'l') {
        if (!ctx -> currentDirContent) return;
        void *child = array_get_element(ctx -> currentDirContent, ctx -> selectionIndex);
        if (!child) return;
        go_to_subdirectory(ctx, *(StringView **)child);
    }
    else if (input == 'q') {
        ctx -> running = 0;
    }
}
