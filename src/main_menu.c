#include "include/main_menu.h"

#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "include/dynarray.h"
#include "include/files.h"
#include "include/path_menu.h"
#include "include/stringview.h"
#include "include/file_manager.h"
#include "include/ui.h"

void main_menu_draw(AppContext *ctx) {
    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    int x, y;
    getmaxyx(stdscr, y, x);

    StringView *currentDirTrunc = sv_truncate_left(ctx -> currentDir, x - HORIZONTAL_VIEWPORT_DIFF, "...");
    mvprintw(1, 1, ""SV_FMT"", SV_ARGS(currentDirTrunc));
    sv_free(currentDirTrunc);

    mvwhline(stdscr, 2, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);
    mvwhline(stdscr, y - 3, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);

    char statusLine[256];
    sprintf(statusLine, "C: %zu X: %zu [H] - Help",
        ctx -> markedForCopy -> count,
        ctx -> markedForCut -> count);

    StringView *statusSv = sv_from_c_str(statusLine);
    StringView *statusSvTrunc = sv_truncate_right(statusSv, x - HORIZONTAL_VIEWPORT_DIFF, "...");
    sv_free(statusSv);
    mvprintw(y - 2, 1, ""SV_FMT"", SV_ARGS(statusSvTrunc));
    sv_free(statusSvTrunc);

    Array *items = ctx -> currentDirContent;

    if (items) {
        if (!items -> count) {
            mvprintw(VIEWPORT_TOP_PADDING, VIEWPORT_LEFT_PADDING, "Nothing to see here...");
        }
        for (int i = 0; i < items -> count && i + VERTICAL_VIEWPORT_DIFF < y; ++i) {
            int index = i + ctx -> scrollOffset;
            StringView *item_sv = sv_truncate_right(*(StringView **)array_get_element(items, index), x - HORIZONTAL_VIEWPORT_DIFF, "...");
            StringView *abs_path = append_to_path(ctx -> currentDir, item_sv);
            char *dir_str = sv_to_c_str(item_sv);
            if (is_file(abs_path)) {
                attron(COLOR_PAIR(2));
            }
            if (index == ctx -> selectionIndex) {
                attron(COLOR_PAIR(1));
            }
            mvprintw(i + VIEWPORT_TOP_PADDING, VIEWPORT_LEFT_PADDING, dir_str);
            attroff(COLOR_PAIR(1));
            attroff(COLOR_PAIR(2));
            free(dir_str);
            sv_free(abs_path);
        }
    } else {
        switch (errno) {
            case EACCES:
                mvprintw(3, 1, "Failed to open directory: permission denied");
                break;
            case ENOENT:
                mvprintw(3, 1, "Failed to open directory: not found");
                break;
            case ENOTDIR:
                mvprintw(3, 1, "Failed to open directory: not a directory");
                break;
            default:
                mvprintw(3, 1, "Failed to open directory, error code: %d", errno);
                break;
        }
    }
}

static void go_to_parent(AppContext *ctx) {
    StringView *parent = get_parent_dir(ctx -> currentDir);
    sv_free(ctx -> currentDir);
    ctx -> currentDir = parent;

    if (ctx -> currentDirContent) {
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);
    }

    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
    ctx -> selectionIndex = 0;
    ctx -> scrollOffset = 0;
}

static void open_item(AppContext *ctx, const StringView *selection) {
    StringView *child_path = append_to_path(ctx -> currentDir, selection);
    if (is_directory(child_path)) {
        sv_free(ctx -> currentDir);
        ctx -> currentDir = child_path;
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);

        ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
        ctx -> selectionIndex = 0;
        ctx -> scrollOffset = 0;
        return;
    }
    if (is_file(child_path)) {
        char *cmd = malloc(strlen("xdg-open  &> /dev/null") + child_path -> len + 1);
        sprintf(cmd, "xdg-open "SV_FMT" &> /dev/null", SV_ARGS(child_path));
        int res = system(cmd);
    }
    sv_free(child_path);
}

static void mark_selected_for_copy(AppContext *ctx, const StringView *selection) {
    StringView *child_path = append_to_path(ctx -> currentDir, selection);
    if (!(is_directory(child_path) || is_file(child_path))) {
        sv_free(child_path);
        return;
    }
    mark_for_copy(ctx, child_path);
}

static void mark_selected_for_cut(AppContext *ctx, const StringView *selection) {
    StringView *child_path = append_to_path(ctx -> currentDir, selection);
    if (!(is_directory(child_path) || is_file(child_path))) {
        sv_free(child_path);
        return;
    }
    mark_for_cut(ctx, child_path);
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

void main_menu_handle_interaction(int input, AppContext *ctx) {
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
        void *selection = array_get_element(ctx -> currentDirContent, ctx -> selectionIndex);
        if (!selection) return;
        open_item(ctx, *(StringView **)selection);
    }
    else if (input == '\n') {
        ctx -> extraContext = pm_context_init();
        ctx -> uiDrawer = path_menu_draw;
        ctx -> interactionHandler = path_menu_handle_interaction;
        curs_set(1);
    }
    else if (input == 'c') {
        if (!ctx -> currentDirContent) return;
        void *selection = array_get_element(ctx -> currentDirContent, ctx -> selectionIndex);
        if (!selection) return;
        mark_selected_for_copy(ctx, *(StringView **)selection);
    }
    else if (input == 'x') {
        if (!ctx -> currentDirContent) return;
        void *selection = array_get_element(ctx -> currentDirContent, ctx -> selectionIndex);
        if (!selection) return;
        mark_selected_for_cut(ctx, *(StringView **)selection);
    }
    else if (input == 'v') {

    }
    else if (input == 'z') {
        clear_marked(ctx);
    }
    else if (input == 'q') {
        ctx -> running = 0;
    }
}
