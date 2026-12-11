#include "path_menu.h"

#include <ctype.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "main_menu.h"
#include "files.h"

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

        StringView *newPath = get_absolute_path(inputPath);
        sv_free(inputPath);

        /*if (!is_directory(newPath)) {
            sv_free(newPath);
            newPath = sv_from_c_str("/");
        }*/

        sv_free(ctx -> currentDir);
        ctx -> currentDir = newPath;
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
        // TODO: figure out how to avoid stuff like arrow keys
        array_push_element(pm_ctx -> path, &input);
        move(/*1, pm_ctx -> path -> count + 1*/0, 0);
        refresh();
    }
}
void path_menu_draw(AppContext *ctx) {
    const PathMenuContext *pm_ctx = ctx -> extraContext;
    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');
    mvprintw(1, 1, "%.*s", (int)pm_ctx -> path -> count, (char *)pm_ctx -> path -> items);


    int x, y;
    getmaxyx(stdscr, y, x);

    mvwhline(stdscr, 2, VIEWPORT_LEFT_PADDING, '-', x - HORIZONTAL_VIEWPORT_DIFF);

}
