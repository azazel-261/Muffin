#include "include/help_menu.h"

#include <ncurses.h>

#define VIEWPORT_TOP_PADDING_OVERRIDE
#define VIEWPORT_TOP_PADDING 1

#include "include/main_menu.h"
#include "include/ui.h"

void help_menu_draw(AppContext *ctx) {
    wborder(stdscr, '|', '|', '-', '-', '+', '+', '+', '+');

    int x, y;
    getmaxyx(stdscr, y, x);

    WINDOW *window = derwin(stdscr, y - VERTICAL_VIEWPORT_DIFF, x - HORIZONTAL_VIEWPORT_DIFF, 1, 1);
    scrollok(window, TRUE);

    wprintw(window, "=== MUFFIN HELP MENU ===\n"
                    "\n= navigating =\n\n"
                    "Up/Down / K/J - move up and down\n"
                    "Left / H - exit the current directory\n"
                    "Right / L - open the selected directory / file (via xdg-open)\n"
                    "Enter - start typing your path manually. Enter again to confirm\n"
                    "\n= managing files =\n\n"
                    "C - mark file for copying\n"
                    "X - mark file for moving\n"
                    "Z - clear marked files\n"
                    "V - move / copy all marked files here\n"
                    "D - mark file for deletion. Press again to delete\n"
                    "\n= misc =\n\n"
                    "? - show or hide this menu\n"
                    "Q - exit the app");

    wrefresh(window);
    delwin(window);
}

void help_menu_handle_interaction(int input, AppContext *ctx) {
    if (input == '?') {
        ctx -> uiDrawer = main_menu_draw;
        ctx -> interactionHandler = main_menu_handle_interaction;
    }
    else if (input == 'q') {
        ctx -> running = 0;
    }
}
