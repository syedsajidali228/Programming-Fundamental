// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 1

#include <stdio.h>
#include <stdlib.h>

// now below code use for make empty grid with malloc :
int **make_grid(int size) {
    int **grid;
    int row;

    grid = (int **)malloc(size * sizeof(int *));
    if (grid == NULL)
        return NULL;

// now below code use for give memory to every row :
    for (row = 0; row < size; row++) {
        grid[row] = (int *)malloc(size * sizeof(int));
        if (grid[row] == NULL) {
            while (row > 0) {
                row--;
                free(grid[row]);
            }
            free(grid);
            return NULL;
        }
    }

    return grid;
}

// now below code use for free grid when work is done :
void free_grid(int **grid, int size) {
    int row;

    for (row = 0; row < size; row++)
        free(grid[row]);
    free(grid);
}

// now below code use for count live cells around one cell :
int count_live(int **grid, int size, int row, int col) {
    int near_row;
    int near_col;
    int live = 0;

    for (near_row = row - 1; near_row <= row + 1; near_row++) {
        for (near_col = col - 1; near_col <= col + 1; near_col++) {

// now below code use for skip the same cell :
            if (near_row == row && near_col == col)
                continue;

// now below code use for stay inside grid border :
            if (near_row >= 0 && near_row < size && near_col >= 0 && near_col < size)
                live = live + grid[near_row][near_col];
        }
    }

    return live;
}

// now below code use for print one grid on screen :
void show_grid(int **grid, int size, int gen) {
    int row;
    int col;

    printf("Generation %d:\n", gen);

    for (row = 0; row < size; row++) {
        for (col = 0; col < size; col++)
            printf("%d ", grid[row][col]);
        printf("\n");
    }

    printf("\n");
}

// now below code use for start main work of game :
int main(int argc, char **argv) {
    FILE *file;
    int size;
    int gens;
    int row;
    int col;
    int gen;
    int live;
    int **curr_grid;
    int **next_grid;
    int **temp_grid;

// now below code use for check user give file name or not :
    if (argc != 2) {
        printf("Usage: %s file_name\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Could not open %s\n", argv[1]);
        return 1;
    }

// now below code use for read size and generation from file :
    if (fscanf(file, "%d %d", &size, &gens) != 2 || size < 1 || gens < 0) {
        printf("Bad file header\n");
        fclose(file);
        return 1;
    }

// now below code use for make two grids curr and next :
    curr_grid = make_grid(size);
    next_grid = make_grid(size);

    if (curr_grid == NULL || next_grid == NULL) {
        printf("Memory allocation failed\n");
        if (curr_grid != NULL)
            free_grid(curr_grid, size);
        if (next_grid != NULL)
            free_grid(next_grid, size);
        fclose(file);
        return 1;
    }

// now below code use for fill first grid from file :
    for (row = 0; row < size; row++) {
        for (col = 0; col < size; col++) {
            if (fscanf(file, "%d", &curr_grid[row][col]) != 1) {
                printf("Bad grid data\n");
                free_grid(curr_grid, size);
                free_grid(next_grid, size);
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    show_grid(curr_grid, size, 0);

// now below code use for make all generations one by one :
    for (gen = 1; gen <= gens; gen++) {

// now below code use for apply life rule on every cell :
        for (row = 0; row < size; row++) {
            for (col = 0; col < size; col++) {
                live = count_live(curr_grid, size, row, col);

                if (curr_grid[row][col] == 1) {
                    if (live == 2 || live == 3)
                        next_grid[row][col] = 1;
                    else
                        next_grid[row][col] = 0;
                } else {
                    if (live == 3)
                        next_grid[row][col] = 1;
                    else
                        next_grid[row][col] = 0;
                }
            }
        }

// now below code use for swap curr grid and next grid :
        temp_grid = curr_grid;
        curr_grid = next_grid;
        next_grid = temp_grid;

        show_grid(curr_grid, size, gen);
    }

// now below code use for free memory before finish :
    free_grid(curr_grid, size);
    free_grid(next_grid, size);
    return 0;
}
