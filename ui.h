#ifndef MUFFIN_UI_H
#define MUFFIN_UI_H

#include "context.h"

void redraw_app(const AppContext *context);
void handle_interaction(int input, AppContext *ctx);

#endif //MUFFIN_UI_H
