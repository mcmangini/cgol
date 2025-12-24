/*
 * cgol.c
 *
 * This program implements Conway's Game of Life in the terminal
 * using ncurses.
 *
 * Author (2025):
 *      Mark C. Mangini (mark.c.mangini@gmail.com)
 *                      (github.com/mcmangini)
 */

#include <limits.h>
#include <ncurses.h>
#include <stdio.h>
#include <string.h>

#include "point.h"
#include "grid.h"

enum game_state {
    RUNNING,
    PAUSED,
    GAME_OVER
};

void print_usage(void)
{
    // Print the usage message.
    char *usage_msg =
        "Usage: cgol [OPTION]\n"
        "Play Conway's Game of Life in the terminal using ncurses.";

    printf("%s\n", usage_msg);
}

int main(int argc, char *argv[])
{
    enum game_state state;
    int row, col, ch, step_col;
    int grid[GRID_SIZE_Y][GRID_SIZE_X] = {{0}};

    // Parse arguments
    if (argc > 2) {
        printf("Too many arguments (\"cgol --help\" for help)\n");
        return 1;
    }
    if (argc == 2 && (strcmp(argv[1], "-h") == 0 ||
                strcmp(argv[1], "--help") == 0)) {
        print_usage();
        return 0;
    }

    // Initiate ncurses
    initscr();
    if (has_colors() == FALSE) {
        endwin();
        printf("Terminal does not support color\n");
        return 1;
    }
    use_default_colors();
    start_color();
    init_pair(DEAD, -1, -1);
    init_pair(ALIVE, COLOR_BLACK, COLOR_WHITE);

    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    getmaxyx(stdscr, row, col);

    clear();
    halfdelay(5);
    init_grid(grid);
    render_grid(grid, row, col);
    state = RUNNING;
    refresh();

    // Main loop
    while ((ch = getch()) != 'q') {
        // Flags
        int refresh_screen = 0;
        int reset = 0;

        // Check for these inputs regardless of state
        if (ch == KEY_RESIZE) {
            getmaxyx(stdscr, row, col);
            refresh_screen = 1;
        } else if (state == RUNNING) {
            // Check these only when running
            if (ch == ERR) {
                update_grid(grid);
                // Game is over if all tiles on grid are dead
                if () {
                    state = GAME_OVER;
                    continue;
                }
                refresh_screen = 1;
            } else if (ch == 'p') {
                state = PAUSED;
            } else if (ch == 'r') {
                reset = 1;
            } else if (ch == '1') {
                halfdelay(10);
            } else if (ch == '2') {
                halfdelay(5);
            } else if (ch == '3') {
                halfdelay(1);
            }
        } else if (state == PAUSED) {
            // Check these only when paused
            if (ch == 'p') {
                state = RUNNING;
            }
        } else if (state == GAME_OVER) {
            // Check these only when game over
            if (ch == 'r') {
                reset = 1;
            }
        }

        // Check flags
        if (reset) {
            init_grid(grid);
            state = RUNNING;
            refresh_screen = 1;
        }
        if (refresh_screen) {
            if (ch != ERR) {
                clear();
            }
            render_grid(grid, row, col);
            refresh();
        }
    }

    // Clean-up
    endwin();
    return 0;
}
