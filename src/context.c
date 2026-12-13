#include "include/context.h"

#include <stdlib.h>
#include <string.h>

#include "include/main_menu.h"
#include "include/path_menu.h"

AppContext *context_init() {
    AppContext *ctx = malloc(sizeof(AppContext));
    memset(ctx, 0, sizeof(AppContext));

    ctx -> markedForCopy = array_create(sizeof(StringView *), 0);
    ctx -> markedForCut = array_create(sizeof(StringView *), 0);

    ctx -> running = 1;

    return ctx;
}

void context_free(AppContext *ctx) {
    if (!ctx) return;
    extra_context_clear(&ctx -> extraContext);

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

void extra_context_clear(ExtraAppContext *e_ctx) {
    switch (e_ctx -> type) {
        case NONE: return;
        case MAIN_MENU_CONTEXT: {
            pm_context_free(e_ctx -> ptr.pm_ctx);
        } break;
        case PATH_MENU_CONTEXT: {
            mm_context_free(e_ctx -> ptr.mm_ctx);
        } break;
        default: break;
    }
    memset(e_ctx, 0, sizeof(ExtraAppContext));
}
