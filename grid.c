/*
 * grid.c
 */

#include <ncurses.h>

#include "grid.h"

void change_tile(int grid[][GRID_SIZE_X], point *p)
{
    /*
     * Change state of a tile on the grid.
     *
     * param grid - The 2D grid array that holds the tile
     * param p - Pointer to the coordinates of the tile on the grid
     */
    grid[p->y][p->x] = (grid[p->y][p->x] + 1) % 2;
}

void init_grid(int grid[][GRID_SIZE_X])
{
    /*
     * Initialize all tiles on grid with a value of 0 (dead).
     *
     * param grid - Grid to be initialized
     */
    for (int i = 0; i < GRID_SIZE_Y; i++) {
        for (int j = 0; j < GRID_SIZE_X; j++) {
            grid[i][j] = 0;
        }
    }
}

void render_grid(int grid[][GRID_SIZE_X], int row, int col)
{
    /*
     * Draw the grid on the terminal.
     *
     * param grid - Grid to render
     * param row - Number of rows (lines) in the terminal
     * param col - Number of columns in the terminal
     */
    point start_p = {0, 0};

    for (int i = 0; i < GRID_SIZE_Y; i++) {
        for (int j = 0; j < GRID_SIZE_X; j++) {
            char s[3] = "  ";
            // Render tile
            attron(COLOR_PAIR(grid[i][j]));
            mvprintw(start_p.y + i, start_p.x + j * 2, "%s", s);
            attroff(COLOR_PAIR(grid[i][j]));
        }
    }
}

void update_grid(int grid[][GRID_SIZE_X])
{
    /* Update grid based on current state.
     *
     * param grid - Grid to be updated
     */
}
