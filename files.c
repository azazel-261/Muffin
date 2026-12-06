#include "files.h"
#include "stringview.h"
#include "context.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>

Array *list_directory_content(StringView *dir) {
    char *path = sv_to_c_str(dir);
    DIR *directory = opendir(path);

    if (!directory) return NULL;

    Array *arr = array_create(sizeof(StringView *), 25);

    struct dirent *entry;
    while ((entry = readdir(directory)) != NULL) {
        StringView *item = sv_from_c_str(entry -> d_name);
        char *cstr= sv_to_c_str(item);
        if (!strcmp(cstr, ".") || !strcmp(cstr, "..")) {
            free(cstr);
            sv_free(item);
            continue;
        }
        array_push_element(arr, &item);
        free(cstr);
    }

    free(directory);
    free(path);

    return arr;
}

void go_to_parent(AppContext *ctx) {
    char *currentDir = sv_to_c_str(ctx -> currentDir);
    char *parent = dirname(currentDir);
    sv_free(ctx -> currentDir);

    ctx -> currentDir = sv_from_c_str(parent);

    for (int i = 0; i < ctx -> currentDirContent -> count; ++i) {
        sv_free(*(StringView **)array_get_element(ctx -> currentDirContent, i));
    }
    array_free(ctx -> currentDirContent);

    ctx -> currentDirContent = list_directory_content(ctx -> currentDir);

    free(parent);
}
