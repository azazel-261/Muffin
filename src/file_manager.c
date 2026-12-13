#include "include/file_manager.h"

#include <stdio.h>
#include <stdlib.h>

void mark_for_copy(const AppContext *ctx, StringView *file) {
    for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCopy, i);
        if (!sv_cmp(file, mark)) return;
    }
    for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCut, i);
        if (!sv_cmp(file, mark)) return;
    }
    array_push_element(ctx -> markedForCopy, &file);
}
void mark_for_cut(const AppContext *ctx, StringView *file) {
    for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCopy, i);
        if (!sv_cmp(file, mark)) return;
    }
    for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCut, i);
        if (!sv_cmp(file, mark)) return;
    }
    array_push_element(ctx -> markedForCut, &file);
}

void paste_marked(const AppContext *ctx, const StringView *dest) {
    for (int i = 0; i < ctx -> markedForCopy -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCopy, i);
        char command[dest -> len + mark -> len + 64];
        sprintf(command, "cp \""SV_FMT"\" \""SV_FMT"\" &> /dev/null", SV_ARGS(mark), SV_ARGS(dest));
        system(command);
    }
    for (int i = 0; i < ctx -> markedForCut -> count; ++i) {
        const StringView *mark = *(StringView **)array_get_element(ctx -> markedForCut, i);
        char command[dest -> len + mark -> len + 64];
        sprintf(command, "mv \""SV_FMT"\" \""SV_FMT"\" &> /dev/null", SV_ARGS(mark), SV_ARGS(dest));
        system(command);
    }

    clear_marked(ctx);
}

void clear_marked(const AppContext *ctx) {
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