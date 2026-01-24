#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "grid.h"

void print_complete_neighbor_count(grid *g);
void print_diagnostics(grid *g);
void print_grid(grid *g);
void print_grid_vars(grid *g);
void print_neighbor_count(grid *g, point *p);
void print_rounds(grid *g, size_t rounds);
void set_cells(grid *g, uint8_t new_cells[][5]);

void print_complete_neighbor_count(grid *g)
{
    printf("(y, x): Neighbors\n");
    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            point p = {i, j};
            print_neighbor_count(g, &p);
        }
    }
}

void print_diagnostics(grid *g)
{
    print_grid(g);
    printf("\n");
    print_grid_vars(g);
    printf("\n");
    print_complete_neighbor_count(g);

}

void print_grid(grid *g)
{
    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            printf("%d ", g->cells[i][j]);
        }
        printf("\n");
    }
}

void print_grid_vars(grid *g)
{
    printf("Rows: %zu\n", g->rows);
    printf("Columns: %zu\n", g->cols);
    printf("Population: %zu\n", g->population);
}

void print_neighbor_count(grid *g, point *p)
{
    size_t count = get_neighbor_count(g, p, false);
    char *status;
    if (g->cells[p->y][p->x] == 0) {
        status = "DEAD";
    } else {
        status = "ALIVE";
    }
    printf("(%d, %d)[%s]: %zu\n", p->y, p->x, status, count);
}

void print_rounds(grid *g, size_t rounds)
{
    for (size_t i = 0; i < rounds; i++) {
        printf("Round %zu\n\n", i + 1);
        print_diagnostics(g);
        update_grid(g, false);
        printf("\n");
    }
}

void set_cells(grid *g, uint8_t new_cells[][5])
{
    g->population = 0;
    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            g->cells[i][j] = new_cells[i][j];
            if (g->cells[i][j] == ALIVE) {
                g->population += 1;
            }
        }
    }
}

int main(void)
{
    grid *test_grid = new_grid(5, 5);
    srand(time(NULL));
    randomize_cells(test_grid, 0.5);
    // size_t cells[][5] = {
    //     {0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0},
    //     {0, 1, 1, 1, 0},
    //     {0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0}
    // };
    // set_cells(test_grid, cells);
    print_rounds(test_grid, 5);

    exit(EXIT_SUCCESS);
}
