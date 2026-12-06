#include <stdlib.h>

#include "context.h"
#include "stringview.h"
#include "files.h"

AppContext *context_init() {
    AppContext *ctx = malloc(sizeof(AppContext));

    ctx -> currentDir = sv_from_c_str("/home/zya");
    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);

    ctx -> selectionIndex = 0;
    ctx -> scrollOffset = 0;
    ctx -> running = 1;

    return ctx;
}

void context_free(AppContext *ctx) {
    sv_free(ctx -> currentDir);
    for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
        sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
    }
    array_free(ctx -> currentDirContent);
    free(ctx);
}
