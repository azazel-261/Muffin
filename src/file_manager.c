#include "include/file_manager.h"

void markForCopy(AppContext *ctx, StringView *file) {
    for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCopy, i);
        if (!sv_cmp(file, mark)) return;
    }
    array_push_element(ctx -> markedForCopy, &file);
}
void markForCut(AppContext *ctx, StringView *file) {
    for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCut, i);
        if (!sv_cmp(file, mark)) return;
    }
    array_push_element(ctx -> markedForCut, &file);
}

void pasteMarked(AppContext *ctx, StringView *dest) {
    // TODO: copy and move files
}

void clearMarked(AppContext *ctx) {
    for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
        StringView *mark = *(StringView **)array_get_element(ctx -> markedForCopy, i);
        sv_free(mark);
    }
    ctx -> markedForCopy -> count = 0;
    for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
        StringView *mark = *(StringView **)array_get_element(ctx -> markedForCut, i);
        sv_free(mark);
    }
    ctx -> markedForCut -> count = 0;
}