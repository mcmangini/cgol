/*
 * grid.c
 */

#include <limits.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grid.h"

#ifdef PATTERNS_DIR
    const char* patterns_dir = PATTERNS_DIR;
#else
    #error "PATTERNS_DIR is not defined. Exiting."
#endif

void copy_grid(grid *dst, grid *src)
{
    /*
     * Copy src grid to dst grid.
     *
     * param dst - The destination grid
     * param src - The source grid
     */
    if (dst->rows != src->rows || dst->cols != src->cols) {
        fprintf(stderr,
                "Error: copy_grid: Grid dimensions do not match\n");
        fprintf(stderr, "  dst: rows = %zu, cols = %zu\n",
                dst->rows, dst->cols);
        fprintf(stderr, "  src: rows = %zu, cols = %zu\n",
                src->rows, src->cols);
        endwin();
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < dst->rows; i++) {
        for (size_t j = 0; j < dst->cols; j++) {
            dst->cells[i][j] = src->cells[i][j];
        }
    }
    dst->population = src->population;
}

void free_grid(grid *g)
{
    /*
     * Free the grid and its cells.
     *
     * param g - Pointer to the grid to free
     */
    for (size_t i = 0; i < g->rows; i++) {
        free(g->cells[i]);
    }
    free(g->cells);
    free(g);
}

uint8_t get_neighbor_count(grid *g, point *p, bool wrap_edges)
{
    /*
     * Count number of ALIVE cells neighboring point p and return result.
     *
     * param g - Pointer to the grid where counting will take place
     * param p - Pointer to the point whose neighbors will be counted
     * param wrap_edges - If true, opposite edges are considered
     *      neighbors
     * return - Number of neighbors with value ALIVE
     */
    uint8_t count = 0;

    for (int8_t i = -1; i < 2; i++) {
        for (int8_t j = -1; j < 2; j++) {
            point n = {p->y + i, p->x + j};
            if (wrap_edges) {
                point *np = &n;
                if (n.y < 0) {
                    np->y = g->rows - 1;
                }
                if (n.y >= g->rows) {
                    np->y = 0;
                }
                if (n.x < 0) {
                    np->x = g->cols - 1;
                }
                if (n.x >= g->cols) {
                    np->x = 0;
                }
            }

            if (n.y < 0 || n.y >= g->rows || n.x < 0 || n.x >= g->cols
                    || (i == 0 && j == 0)) {
                continue;
            } else {
                count += g->cells[n.y][n.x];
            }
        }
    }
    return count;
}

void init_grid(grid *g, size_t rows, size_t cols)
{
    /*
     * Set size and initial population of the grid and allocate space
     * for its cells.
     *
     * param g - Pointer to the grid to be initialized
     * param rows - Number of rows the grid will contain
     * param cols - Number of columns the grid will contain
     */
    g->rows = rows;
    g->cols = cols;
    g->cells = malloc(rows * sizeof(size_t *));
    for (size_t i = 0; i < rows; i++) {
        g->cells[i] = malloc(cols * sizeof(size_t));
        for (size_t j = 0; j < cols; j++) {
            g->cells[i][j] = DEAD;
        }
    }
    g->population = 0;
}

grid* load_grid_from_file(const char *pattern_name)
{
    /*
     * Create and return a grid from a grid file.
     *   Valid grid files are .txt files of the format:
     *     {rows}x{cols}
     *     {cell value} ... {cell value}
     *     .                .
     *     .                .
     *     .                .
     *     {cell value} ... {cell value}
     *
     *     Valid {rows} and {cols} are positive integers
     *     Valid {cell values} are 0 for DEAD, 1 for ALIVE
     *
     * param pattern_name - Name of a grid file (without .txt) present in
     *      PATTERNS_DIR
     *      (/usr/local/share/cgol/patterns by default)
     * return - grid constructed from file
     */
    const char *fp_suffix = ".txt";

    size_t prefix_len = strlen(patterns_dir) + 1; // Add / to end
    size_t pattern_len = strlen(pattern_name);
    size_t suffix_len = strlen(fp_suffix);

    char *fp = malloc(prefix_len + pattern_len + suffix_len + 1);
    if (fp == NULL) {
        endwin();
        fprintf(stderr, "Error: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    snprintf(fp, prefix_len + pattern_len + suffix_len + 1,
            "%s%s%s%s",
            patterns_dir, "/", pattern_name, fp_suffix);

    FILE *file = fopen(fp, "r");
    if (file == NULL) {
        endwin();
        fprintf(stderr, "Error: Unable to open file \"%s\"\n", fp);
        exit(EXIT_FAILURE);
    }
    char line[256];
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        endwin();
        fprintf(stderr, "Error: Unable to read dimensions\n");
        exit(EXIT_FAILURE);
    }
    // Valid dimensions are of the form rowsxcols
    int rows, cols;
    if (sscanf(line, "%dx%d", &rows, &cols) != 2) {
        fclose(file);
        endwin();
        fprintf(stderr, "Error: Invalid dimensions\n");
        exit(EXIT_FAILURE);
    }
    grid *g = new_grid(rows, cols);
    for (size_t i = 0; i < rows; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            fclose(file);
            free_grid(g);
            endwin();
            fprintf(stderr, "Error: Unexpected EOF\n");
            exit(EXIT_FAILURE);
        }
        for (size_t j = 0; j < cols; j++) {
            if (line[j] == '0') {
                g->cells[i][j] = DEAD;
            } else if (line[j] == '1') {
                g->cells[i][j] = ALIVE;
                g->population++;
            } else {
                fclose(file);
                free_grid(g);
                endwin();
                fprintf(stderr, "Error: Invalid cell value\n");
                exit(EXIT_FAILURE);
            }
        }
    }
    fclose(file);
    free(fp);

    return g;
}

grid* new_grid(size_t rows, size_t cols)
{
    /*
     * Create and return a new grid.
     *
     * param rows - Number of rows in grid
     * param cols - Number of columns in grid
     * return - initialized grid
     */
    grid *g = malloc(sizeof(grid));
    if (g == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        endwin();
        exit(EXIT_FAILURE);
    }
    init_grid(g, rows, cols);

    return g;
}

void randomize_cells(grid *g, float spawn_rate)
{
    /*
     * Set all cells in grid to either alive or dead according to
     * spawn rate.
     *
     * param g - Pointer to the grid whose cells will be randomized
     * param spawn_rate - Rate at which cells will spawn.
     *   If random value is between 0 and spawn_rate (inclusive), cell
     *   will be set to ALIVE (1).
     *   If random value is between spawn_rate (exclusive) and 1, cell
     *   will be set to DEAD (0).
     */
    g->population = 0;

    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            float r = (float)rand() / RAND_MAX;
            if (r <= spawn_rate) {
                g->cells[i][j] = ALIVE;
                g->population += 1;
            } else {
                g->cells[i][j] = DEAD;
            }
        }
    }
}

void render_grid(grid *g)
{
    /*
     * Draw the grid on the terminal.
     *
     * param g - Pointer to the grid to render
     */
    point start_p = {0, 0};

    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            // Use two characters per cell so they appear more square
            char s[3] = "  ";
            // Render cell
            attron(COLOR_PAIR(g->cells[i][j]));
            mvprintw(start_p.y + i, start_p.x + j * 2, "%s", s);
            attroff(COLOR_PAIR(g->cells[i][j]));
        }
    }
}

void update_grid(grid *g, bool wrap_edges)
{
    /* Update grid according to rules.
     *   Rules:
     *     If cell is:
     *       ALIVE - If cell has less than two neighbors, cell
     *               becomes DEAD
     *               If cell has two or three neighbors, cell
     *               remains ALIVE
     *               If cell has greater than three neighbors, cell
     *               becomes DEAD
     *       DEAD  - If cell has exactly three neighbors, cell
     *               becomes ALIVE
     *
     * param g - Pointer to the grid to be updated
     */
    grid *h = new_grid(g->rows, g->cols);
    h->population = g->population;

    for (size_t i = 0; i < g->rows; i++) {
        for (size_t j = 0; j < g->cols; j++) {
            point p = {i, j};
            uint8_t n_count = get_neighbor_count(g, &p, wrap_edges);

            if (g->cells[i][j] == ALIVE) {
                if (n_count < 2 || n_count > 3) {
                    h->cells[i][j] = DEAD;
                    h->population -= 1;
                } else {
                    h->cells[i][j] = ALIVE;
                }
            } else {
                if (n_count == 3) {
                    h->cells[i][j] = ALIVE;
                    h->population += 1;
                } else {
                    h->cells[i][j] = DEAD;
                }
            }
        }
    }
    copy_grid(g, h);
    free_grid(h);
    if (g->round < UINT_MAX) {
        g->round++;
    }
}
