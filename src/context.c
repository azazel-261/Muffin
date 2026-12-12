#include <stdlib.h>

#include "include/context.h"
#include "include/stringview.h"
#include "include/files.h"
#include "include/main_menu.h"

AppContext *context_init() {
    AppContext *ctx = malloc(sizeof(AppContext));

    char *startDir = getenv("HOME");
    if (!startDir) {
        startDir = "/";
    }

    ctx -> currentDir = sv_from_c_str(startDir);
    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);
    ctx -> interactionHandler = main_menu_handle_interaction;
    ctx -> uiDrawer = main_menu_draw;

    ctx -> markedForCopy = array_create(sizeof(StringView *), 0);
    ctx -> markedForCut = array_create(sizeof(StringView *), 0);

    ctx -> extraContext = NULL;

    ctx -> selectionIndex = 0;
    ctx -> scrollOffset = 0;
    ctx -> running = 1;

    return ctx;
}

void context_free(AppContext *ctx) {
    if (!ctx) return;
    if (ctx -> currentDir) sv_free(ctx -> currentDir);
    if (ctx -> currentDirContent) {
        for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
        }
        array_free(ctx -> currentDirContent);
    }
    if (ctx -> markedForCopy) {
        for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> markedForCopy, i));
        }
        array_free(ctx -> markedForCopy);
    }
    if (ctx -> markedForCut) {
        for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
            sv_free(*(StringView **)array_get_element(ctx -> markedForCut, i));
        }
        array_free(ctx -> markedForCut);
    }
    free(ctx);
}
