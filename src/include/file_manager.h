#ifndef MUFFIN_FILE_MANAGER_H
#define MUFFIN_FILE_MANAGER_H

#include "stringview.h"
#include "context.h"

void mark_for_copy(const AppContext *ctx, StringView *file);
void mark_for_cut(const AppContext *ctx, StringView *file);

void paste_marked(const AppContext *ctx, const StringView *dest);

void clear_marked(const AppContext *ctx);

#endif
