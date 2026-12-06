#ifndef MUFFIN_FILES_H
#define MUFFIN_FILES_H

#include "context.h"
#include "dynarray.h"
#include "stringview.h"

// List of stringViews
Array *list_directory_content(StringView *dir);

StringView *get_parent_dir(StringView *current);
StringView *append_to_path(const StringView *current, const StringView *child);

int is_directory(StringView *dir);
int is_file(StringView *dir);

#endif
