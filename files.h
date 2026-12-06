#ifndef MUFFIN_FILES_H
#define MUFFIN_FILES_H

#include "context.h"
#include "dynarray.h"
#include "stringview.h"

// List of stringViews
Array *list_directory_content(StringView *dir);
void go_to_parent(AppContext *ctx);

#endif
