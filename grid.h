#ifndef GRID_H
#define GRID_H

/*
 * grid.h
 */

#include "point.h"

#define GRID_SIZE_Y 201
#define GRID_SIZE_X 201

enum tile_state {
    DEAD,
    ALIVE,
};

void change_tile(int grid[][GRID_SIZE_X], point *p);
void init_grid(int grid[][GRID_SIZE_X]);
void render_grid(int grid[][GRID_SIZE_X], int row, int col);
void update_grid(int grid[][GRID_SIZE_X]);

#endif
