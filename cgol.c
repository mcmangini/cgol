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
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
        "Play Conway's Game of Life in the terminal using ncurses.\n"
        "\n"
        "Options:\n"
        "  -h, --help                 Display this usage message.\n"
        "\n"
        "  -p, --pattern <pattern>    Load a predefined grid.\n"
        "\n"
        "  -w, --wrap                 Wrap the grid at the edges.\n"
        "\n"
        "Patterns:\n"
        "  Patterns are predefined grids represented by .txt files.\n"
        "  The first line of the file specifies the dimensions of the\n"
        "  grid in the format:\n"
        "    <rows>x<columns>\n"
        "\n"
        "  The following lines represent the cells of the grid, with\n"
        "  a '0' representing a DEAD cell and a '1' representing an\n"
        "  ALIVE cell.\n"
        "\n"
        "  Refer to the included pattern files for examples of\n"
        "  proper formatting.\n"
        "\n"
        "  Pattern files are stored at\n"
        "    /usr/local/share/cgol/patterns\n"
        "\n"
        "  by default.\n"
        "\n"
        "  Included patterns are:\n"
        "    beacon\n"
        "    blinker\n"
        "    glider\n"
        "    gosper_glider_gun\n"
        "    hwss\n"
        "    lwss\n"
        "    mwss\n"
        "    pentadeca\n"
        "    pulsar\n"
        "    r-pentomino\n"
        "    toad\n"
        "\n"
        "Application Controls:\n"
        "  q - Quit\n"
        "  p - Pause/Resume\n"
        "  r - Restart\n"
        "  1 - Slow speed\n"
        "  2 - Medium speed\n"
        "  3 - Fast speed\n";

    printf("%s\n", usage_msg);
}

int main(int argc, char *argv[])
{
    enum game_state state = RUNNING;
    bool from_file = false, wrap_edges = false;
    char *pattern_name = NULL;
    int rows = 0, cols = 0, ch = 0;
    float spawn_rate = 0.375;
    grid *main_grid = NULL;

    // Parse arguments
    if (argc > 5) {
        printf("Too many arguments (\"cgol --help\" for help)\n");
        return 1;
    }
    // Prioritize help flag
    for (size_t i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0
                || strcmp(argv[i], "--help") == 0) {
            print_usage();
            return 0;
        }
    }
    for (size_t i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0
                || strcmp(argv[i], "--pattern") == 0) {
            if (i == argc - 1) {
                printf("No pattern provided (\"cgol --help\" for help)\n");
                return 1;
            }
            pattern_name = argv[i+1];
            from_file = true;
            i++;
        } else if (strcmp(argv[i], "-w") == 0
                || strcmp(argv[i], "--wrap") == 0) {
            wrap_edges = true;
        } else {
            printf("Invalid argument \"%s\" (\"cgol --help\" for help)\n",
                    argv[i]);
            return 1;
        }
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

    if (from_file) {
        main_grid = load_grid_from_file(pattern_name);
        rows = main_grid->rows;
        cols = main_grid->cols;
    } else {
        getmaxyx(stdscr, rows, cols);
        main_grid = new_grid(rows, cols / 2);
        srand(time(NULL));
        randomize_cells(main_grid, spawn_rate);
    }

    clear();
    halfdelay(5);
    render_grid(main_grid);
    refresh();

    // Main loop
    while ((ch = getch()) != 'q') {
        // Flags
        bool refresh_screen = 0;
        bool reset = 0;

        if (state == RUNNING) {
            // Check these only when running
            if (ch == ERR) {
                update_grid(main_grid, wrap_edges);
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
        } /*else if (state == GAME_OVER) {
            // Check these only when game over
            reset = 1;
        }*/

        // Check flags
        if (reset) {
            if (from_file) {
                free_grid(main_grid);
                main_grid = load_grid_from_file(pattern_name);
            } else {
                randomize_cells(main_grid, spawn_rate);
            }
            state = RUNNING;
            refresh_screen = 1;
        }
        if (refresh_screen) {
            // if (ch != ERR) {
            //     clear();
            // }
            render_grid(main_grid);
            refresh();
        }
    }

    // Clean-up
    free_grid(main_grid);
    endwin();
    return 0;
}
