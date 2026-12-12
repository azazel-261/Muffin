#ifndef MUFFIN_UI_H
#define MUFFIN_UI_H

#include "context.h"

// TODO: move this to a separate header?
#define VIEWPORT_TOP_PADDING 3
#define VIEWPORT_BOTTOM_PADDING 1
#define VIEWPORT_LEFT_PADDING 1
#define VIEWPORT_RIGHT_PADDING 1

#define VERTICAL_VIEWPORT_DIFF (VIEWPORT_BOTTOM_PADDING + VIEWPORT_TOP_PADDING)
#define HORIZONTAL_VIEWPORT_DIFF (VIEWPORT_LEFT_PADDING + VIEWPORT_RIGHT_PADDING)

void main_menu_draw(AppContext *ctx);
void main_menu_handle_interaction(int input, AppContext *ctx);

#endif //MUFFIN_UI_H
