#include "include/files.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <stdio.h>
#include <sys/stat.h>

#include "include/stringview.h"

int is_valid_path_character(const int c) {
    return c >= 32 && c < 127;
}

Array *list_directory_content(const StringView *dir) {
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

int is_directory(const StringView *dir) {
    struct stat path_stat;
    char *path = sv_to_c_str(dir);
    if (stat(path, &path_stat)) {
        free(path);
        return 0;
    }
    const int isDir = S_ISDIR(path_stat.st_mode);
    free(path);
    return isDir;
}
int is_file(const StringView *dir) {
    struct stat path_stat;
    char *path = sv_to_c_str(dir);
    if (stat(path, &path_stat)) {
        free(path);
        return 0;
    }
    const int isFile = S_ISREG(path_stat.st_mode);
    free(path);
    return isFile;
}

StringView *get_parent_dir(const StringView *current) {
    if (!is_directory(current)) return sv_from_c_str("/");

    char *currentDir = sv_to_c_str(current);
    char *parent = dirname(currentDir);

    StringView *parentSv = sv_from_c_str(parent);

    free(parent);
    return parentSv;
}
StringView *append_to_path(const StringView *current, const StringView *child) {
    StringView *path = current -> data[current -> len - 1] != '/'
    ? sv_concat_c_str_right(current, "/")
    : sv_concat_c_str_right(current, "");
    StringView *childDir = sv_concat(path, child);

    sv_free(path);

    return childDir;
}
StringView *get_absolute_path(const StringView *path) {
    char *path_str = sv_to_c_str(path);
    char *abs = realpath(path_str, NULL);
    StringView *sv_abs = sv_from_c_str(abs);

    free(path_str);
    free(abs);

    return sv_abs;
}
