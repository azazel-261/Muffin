#ifndef MUFFIN_FILE_MANAGER_H
#define MUFFIN_FILE_MANAGER_H

#include "stringview.h"
#include "context.h"

void markForCopy(AppContext *ctx, StringView *file);
void markForCut(AppContext *ctx, StringView *file);

void pasteMarked(AppContext *ctx, StringView *dest);

void clearMarked(AppContext *ctx);

#endif
