#include "include/main_menu.h"

#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define VIEWPORT_BOTTOM_PADDING_OVERRIDE
#define VIEWPORT_BOTTOM_PADDING 3

#include "include/dynarray.h"
#include "include/files.h"
#include "include/path_menu.h"
#include "include/stringview.h"
#include "include/file_manager.h"
#include "include/ui.h"
#include "include/context.h"
#include "include/help_menu.h"

MainMenuContext * mm_context_init() {
    MainMenuContext *ctx = malloc(sizeof(MainMenuContext));

    memset(ctx, 0, sizeof(MainMenuContext));

    return ctx;
}

void mm_context_free(MainMenuContext *ctx) {
    if (ctx -> currentDir) sv_free(ctx -> currentDir);
    if (ctx -> currentDirContent) {
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);
    }
    free(ctx);
}

static void mm_refresh_directory_content(MainMenuContext *ctx) {
    if (ctx -> currentDirContent) {
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);
    }
    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
}

void main_menu_draw(AppContext *ctx) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    int x, y;
    getmaxyx(stdscr, y, x);

    StringView *currentDirTrunc = sv_truncate_left(mm_ctx -> currentDir, x - HORIZONTAL_VIEWPORT_DIFF, "...");
    mvprintw(1, 1, ""SV_FMT"", SV_ARGS(currentDirTrunc));
    sv_free(currentDirTrunc);

    mvwhline(stdscr, 2, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);
    mvwhline(stdscr, y - 3, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);

    char statusLine[256];
    sprintf(statusLine, "C: %zu X: %zu [?] - Help",
        ctx -> markedForCopy -> count,
        ctx -> markedForCut -> count);

    StringView *statusSv = sv_from_c_str(statusLine);
    StringView *statusSvTrunc = sv_truncate_right(statusSv, x - HORIZONTAL_VIEWPORT_DIFF, "...");
    sv_free(statusSv);
    mvprintw(y - 2, 1, ""SV_FMT"", SV_ARGS(statusSvTrunc));
    sv_free(statusSvTrunc);

    Array *items = mm_ctx -> currentDirContent;

    if (items) {
        if (!items -> count) {
            mvprintw(VIEWPORT_TOP_PADDING, VIEWPORT_LEFT_PADDING, "Nothing to see here...");
        }
        for (int i = 0; i < items -> count && i + VERTICAL_VIEWPORT_DIFF < y; ++i) {
            int index = i + mm_ctx -> scrollOffset;
            StringView *item_sv = *(StringView **)array_get_element(items, index);
            int marked = 0;
            if (mm_ctx -> markedForDeletion && !sv_cmp(mm_ctx -> markedForDeletion, item_sv)) {
                item_sv = sv_concat_c_str_left("!", item_sv);
                marked = 1;
            }
            StringView *abs_path = append_to_path(mm_ctx -> currentDir, item_sv);
            StringView *item_sv_trunc = sv_truncate_right(item_sv, x - HORIZONTAL_VIEWPORT_DIFF, "...");
            char *dir_str = sv_to_c_str(item_sv);
            if (is_file(abs_path)) {
                attron(COLOR_PAIR(2));
            }
            if (index == mm_ctx -> selectionIndex) {
                attron(COLOR_PAIR(1));
            }
            mvprintw(i + VIEWPORT_TOP_PADDING, VIEWPORT_LEFT_PADDING, ""SV_FMT"", SV_ARGS(item_sv_trunc));
            attroff(COLOR_PAIR(1));
            attroff(COLOR_PAIR(2));
            free(dir_str);
            sv_free(abs_path);
            sv_free(item_sv_trunc);
            if (marked) sv_free(item_sv);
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
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    StringView *parent = get_parent_dir(mm_ctx -> currentDir);
    sv_free(mm_ctx -> currentDir);
    mm_ctx -> currentDir = parent;

    mm_refresh_directory_content(mm_ctx);
    mm_ctx -> selectionIndex = 0;
    mm_ctx -> scrollOffset = 0;
}

static void open_item(AppContext *ctx, const StringView *selection) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    StringView *child_path = append_to_path(mm_ctx -> currentDir, selection);
    if (is_directory(child_path)) {
        sv_free(mm_ctx -> currentDir);
        mm_ctx -> currentDir = child_path;

        mm_refresh_directory_content(mm_ctx);

        mm_ctx -> selectionIndex = 0;
        mm_ctx -> scrollOffset = 0;
        return;
    }
    if (is_file(child_path)) {
        char cmd[child_path -> len + 64];
        sprintf(cmd, "xdg-open \""SV_FMT"\" &> /dev/null", SV_ARGS(child_path));
        system(cmd);
    }
    sv_free(child_path);
}

static void mark_selected_for_copy(AppContext *ctx, const StringView *selection) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    StringView *child_path = append_to_path(mm_ctx -> currentDir, selection);
    if (!(is_directory(child_path) || is_file(child_path))) {
        sv_free(child_path);
        return;
    }
    mark_for_copy(ctx, child_path);
}

static void mark_selected_for_cut(AppContext *ctx, const StringView *selection) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    StringView *child_path = append_to_path(mm_ctx -> currentDir, selection);
    if (!(is_directory(child_path) || is_file(child_path))) {
        sv_free(child_path);
        return;
    }
    mark_for_cut(ctx, child_path);
}

static void delete_selected(const AppContext *ctx, StringView *selection) {
    if (!selection) return;
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;
    StringView *child_path = append_to_path(mm_ctx -> currentDir, selection);

    char command[child_path -> len + 64];
    sprintf(command, "rm -r \""SV_FMT"\" &> /dev/null", SV_ARGS(child_path));
    system(command);

    mm_refresh_directory_content(ctx -> extraContext.ptr.mm_ctx);
    sv_free(child_path);
}

static void scroll_to_selection(AppContext *ctx) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    int viewportHeight = getmaxy(stdscr) - VERTICAL_VIEWPORT_DIFF;
    int viewportStart = mm_ctx -> scrollOffset;
    int viewportEnd = mm_ctx -> scrollOffset + viewportHeight;

    if (mm_ctx -> selectionIndex < viewportStart) {
        mm_ctx -> scrollOffset = mm_ctx -> selectionIndex;
    }
    if (mm_ctx -> selectionIndex + 1 > viewportEnd) {
        mm_ctx -> scrollOffset = mm_ctx -> selectionIndex - viewportHeight + 1;
    }
}

void main_menu_handle_interaction(int input, AppContext *ctx) {
    MainMenuContext *mm_ctx = ctx -> extraContext.ptr.mm_ctx;

    if (!ctx) {
        printf("FATAL: application context is lost\n");
        exit(-1);
    }
    if (input != 'd' && mm_ctx -> markedForDeletion) {
        mm_ctx -> markedForDeletion = NULL;
    }

    switch (input) {
        case KEY_UP:
        case 'k': {
            if (!mm_ctx -> currentDirContent || !mm_ctx -> currentDirContent -> count) return;
            mm_ctx -> selectionIndex -= 1;
            mm_ctx -> selectionIndex %= (int)mm_ctx -> currentDirContent -> count;
            if (mm_ctx -> selectionIndex < 0) mm_ctx -> selectionIndex = mm_ctx -> currentDirContent -> count - 1;
            scroll_to_selection(ctx);
        } break;

        case KEY_DOWN:
        case 'j': {
            if (!mm_ctx -> currentDirContent || !mm_ctx -> currentDirContent -> count) return;
            mm_ctx -> selectionIndex += 1;
            mm_ctx -> selectionIndex %= (int)mm_ctx -> currentDirContent -> count;
            scroll_to_selection(ctx);
        } break;

        case KEY_LEFT:
        case 'h': {
            go_to_parent(ctx);
        } break;

        case KEY_RIGHT:
        case 'l': {
            if (!mm_ctx -> currentDirContent) return;
            void *selection = array_get_element(mm_ctx -> currentDirContent, mm_ctx -> selectionIndex);
            if (!selection) return;
            open_item(ctx, *(StringView **)selection);
        } break;

        case '\n': {
            extra_context_clear(&ctx -> extraContext);
            ctx -> extraContext.type = PATH_MENU_CONTEXT;
            ctx -> extraContext.ptr.pm_ctx = pm_context_init();

            ctx -> uiDrawer = path_menu_draw;
            ctx -> interactionHandler = path_menu_handle_interaction;

            curs_set(1);
        } break;

        case 'd': {
            if (mm_ctx -> markedForDeletion) {
                delete_selected(ctx, mm_ctx -> markedForDeletion);
                mm_ctx -> markedForDeletion = NULL;
            } else {
                if (!mm_ctx -> currentDirContent) return;
                void *selection = array_get_element(mm_ctx -> currentDirContent, mm_ctx -> selectionIndex);
                if (!selection) return;
                mm_ctx -> markedForDeletion = *(StringView **)selection;
            }
        } break;

        case 'c': {
            if (!mm_ctx -> currentDirContent) return;
            void *selection = array_get_element(mm_ctx -> currentDirContent, mm_ctx -> selectionIndex);
            if (!selection) return;
            mark_selected_for_copy(ctx, *(StringView **)selection);
        } break;

        case 'x': {
            if (!mm_ctx -> currentDirContent) return;
            void *selection = array_get_element(mm_ctx -> currentDirContent, mm_ctx -> selectionIndex);
            if (!selection) return;
            mark_selected_for_cut(ctx, *(StringView **)selection);
        } break;

        case 'v': {
            if (!is_directory(mm_ctx -> currentDir)) break;
            paste_marked(ctx, mm_ctx -> currentDir);
            mm_refresh_directory_content(ctx -> extraContext.ptr.mm_ctx);
        } break;

        case 'z': {
            clear_marked(ctx);
        } break;

        case '?': {
            ctx -> uiDrawer = help_menu_draw;
            ctx -> interactionHandler = help_menu_handle_interaction;
        } break;

        case 'q': {
            ctx -> running = 0;
        } break;
        default: break;
    }
}
