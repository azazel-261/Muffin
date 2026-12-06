#include "ui.h"
#include "stringview.h"

#include <ncurses.h>
#include <stdlib.h>

#include "dynarray.h"
#include "files.h"

#define VIEWPORT_TOP_PADDING 3
#define VIEWPORT_BOTTOM_PADDING 1
#define VIEWPORT_LEFT_PADDING 1
#define VIEWPORT_RIGHT_PADDING 1

#define VERTICAL_VIEWPORT_DIFF (VIEWPORT_BOTTOM_PADDING + VIEWPORT_TOP_PADDING)
#define HORIZONTAL_VIEWPORT_DIFF (VIEWPORT_LEFT_PADDING + VIEWPORT_RIGHT_PADDING)

void redraw_app(const AppContext *ctx) {
    erase();

    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    mvprintw(1, 1, ""SV_FMT"", SV_ARGS(ctx -> currentDir));

    int x, y;
    getmaxyx(stdscr, y, x);

    mvwhline(stdscr, 2, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);

    Array *items = ctx -> currentDirContent;

    if (items) {
        for (int i = 0; i < items -> count && i + VERTICAL_VIEWPORT_DIFF < y; ++i) {
            int index = i + ctx -> scrollOffset;
            StringView *dir_sv = *(StringView **)array_get_element(items, index);
            char *dir_str = sv_to_c_str(dir_sv);
            if (index == ctx -> selectionIndex) {
                attron(COLOR_PAIR(1));
            }
            mvprintw(i + VIEWPORT_TOP_PADDING, VIEWPORT_LEFT_PADDING, dir_str);
            attroff(COLOR_PAIR(1));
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
    ctx -> scrollOffset = 0;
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
        ctx -> scrollOffset = 0;
        return;
    }
    sv_free(child);
}

static void scroll_to_selection(AppContext *ctx) {
    int viewportHeight = getmaxy(stdscr) - VERTICAL_VIEWPORT_DIFF;
    int viewportStart = ctx -> scrollOffset;
    int viewportEnd = ctx -> scrollOffset + viewportHeight;

    if (ctx -> selectionIndex < viewportStart) {
        ctx -> scrollOffset = ctx -> selectionIndex;
    }
    if (ctx -> selectionIndex + 1 > viewportEnd) {
        ctx -> scrollOffset = ctx -> selectionIndex - viewportHeight + 1;
    }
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
        if (ctx -> selectionIndex < 0) ctx -> selectionIndex = ctx -> currentDirContent -> count - 1;
        scroll_to_selection(ctx);
    }
    else if (input == KEY_DOWN || input == 'j') {
        if (!ctx -> currentDirContent || !ctx -> currentDirContent -> count) return;
        ctx -> selectionIndex += 1;
        ctx -> selectionIndex %= (int)ctx -> currentDirContent -> count;
        scroll_to_selection(ctx);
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
