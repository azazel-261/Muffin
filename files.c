#include "files.h"
#include "stringview.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <stdio.h>
#include <errno.h>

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

    free(path);
    closedir(directory);

    return arr;
}

int is_directory(StringView *dir) {
    char *path = sv_to_c_str(dir);
    DIR *directory = opendir(path);
    free(path);
    if (directory) {
        closedir(directory);
        return 1;
    }
    if (errno == ENOENT) {
        return 0;
    }
    return errno != ENOTDIR;
}
int is_file(StringView *dir) {
    char *path = sv_to_c_str(dir);
    FILE *file = fopen(path, "r");
    const int isFile = file ? 1 : 0;
    free(path);
    if (file) {
        fclose(file);
        return 1;
    }
    if (errno == ENOENT) {
        return 0;
    }
    return errno != EISDIR;
}

StringView *get_parent_dir(StringView *current) {
    char *currentDir = sv_to_c_str(current);
    char *parent = dirname(currentDir);

    StringView *parentSv = sv_from_c_str(parent);

    free(parent);
    return parentSv;
}
StringView *append_to_path(const StringView *current, const StringView *child) {
    StringView *path = current -> data[current -> len - 1] != '/'
    ? sv_concat_c_str(current, "/")
    : sv_concat_c_str(current, "");
    StringView *childDir = sv_concat(path, child);

    sv_free(path);

    return childDir;
}
