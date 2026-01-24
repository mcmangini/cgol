#ifndef GRID_H
#define GRID_H

/*
 * grid.h
 */

#include <stddef.h>
#include <stdint.h>

#include "point.h"

enum tile_state {
    DEAD,
    ALIVE,
};

typedef struct {
    size_t rows;
    size_t cols;
    uint8_t **cells;
    size_t population;
    size_t round;
} grid;

void copy_grid(grid *dst, grid *src);
void free_grid(grid *g);
uint8_t get_neighbor_count(grid *g, point *p, bool wrap_edges);
void init_grid(grid *g, size_t rows, size_t cols);
grid* load_grid_from_file(const char *pattern_name);
grid* new_grid(size_t rows, size_t cols);
void randomize_cells(grid *g, float spawn_rate);
void render_grid(grid *g);
void update_grid(grid *g, bool wrap_edges);

#endif
