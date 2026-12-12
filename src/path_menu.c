#include "include/path_menu.h"

#include <ctype.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "include/main_menu.h"
#include "include/files.h"
#include "include/ui.h"

PathMenuContext *pm_context_init() {
    PathMenuContext *pm_ctx = malloc(sizeof(PathMenuContext));
    pm_ctx -> path = array_create(sizeof(char), 0);
    return pm_ctx;
}
void pm_context_free(PathMenuContext *ctx) {
    array_free(ctx -> path);
    free(ctx);
}

void path_menu_handle_interaction(const int input, AppContext *ctx) {
    PathMenuContext *pm_ctx = ctx -> extraContext;
    if (input == '\n') {
        StringView *inputPath = sv_empty();

        inputPath -> len = pm_ctx -> path -> count;
        inputPath -> data = malloc(sizeof(char) * inputPath -> len);
        memcpy(inputPath -> data, pm_ctx -> path -> items, inputPath -> len);

        sv_free(ctx -> currentDir);
        ctx -> currentDir = inputPath;
        pm_context_free(pm_ctx);

        if (ctx -> currentDirContent) {
            for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
                sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
            }
            array_free(ctx -> currentDirContent);
        }
        ctx -> currentDirContent = list_directory_content(ctx -> currentDir);

        ctx -> extraContext = NULL;
        ctx -> uiDrawer = main_menu_draw;
        ctx -> interactionHandler = main_menu_handle_interaction;

        curs_set(0);
    }
    else if (input == 0) {

    }
    else if (input == KEY_BACKSPACE) {
        array_pop_element(pm_ctx -> path);
    }
    else if (is_valid_path_character(input)) {
        array_push_element(pm_ctx -> path, &input);
    }
}

void path_menu_draw(AppContext *ctx) {
    const PathMenuContext *pm_ctx = ctx -> extraContext;
    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    StringView *inputPath = sv_empty();
    int screenWidth = getmaxx(stdscr);

    inputPath -> len = pm_ctx -> path -> count;
    inputPath -> data = malloc(sizeof(char) * inputPath -> len);
    memcpy(inputPath -> data, pm_ctx -> path -> items, inputPath -> len);

    StringView *inputPathTruncated = sv_truncate_left(inputPath, screenWidth - HORIZONTAL_VIEWPORT_DIFF - 1, "...");
    mvprintw(1, 1, ""SV_FMT"", SV_ARGS(inputPathTruncated));

    sv_free(inputPath);
    sv_free(inputPathTruncated);

    int x, y;
    getmaxyx(stdscr, y, x);

    mvwhline(stdscr, 2, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);

    // Leave this at the very end to display the typing indicator properly
    move(1, (int)pm_ctx -> path -> count + 1 <= screenWidth - 2 ? (int)pm_ctx -> path -> count + 1 : screenWidth - 2);
}
