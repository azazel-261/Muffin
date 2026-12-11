#ifndef MUFFIN_FILES_H
#define MUFFIN_FILES_H

#include "context.h"
#include "dynarray.h"
#include "stringview.h"

// List of stringViews
Array *list_directory_content(const StringView *dir);

StringView *get_parent_dir(const StringView *current);
StringView *append_to_path(const StringView *current, const StringView *child);
StringView *get_absolute_path(const StringView *path);

int is_directory(const StringView *dir);
int is_file(const StringView *dir);

int is_valid_path_character(int c);

#endif
