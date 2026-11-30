// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q1 - CONWAY'S GAME OF LIFE

#include <stdio.h>
#include <stdlib.h>

int **create_grid(int grid_size)
{
    int **grid;
    int row;

    grid = (int **)malloc(grid_size * sizeof(int *));
    if (grid == NULL)
    {
        return NULL;
    }

    for (row = 0; row < grid_size; row++)
    {
        grid[row] = (int *)malloc(grid_size * sizeof(int));
        if (grid[row] == NULL)
        {
            for (int free_row = 0; free_row < row; free_row++)
            {
                free(grid[free_row]);
            }
            free(grid);
            return NULL;
        }
    }

    return grid;
}

void free_grid(int **grid, int grid_size)
{
    int row;

    for (row = 0; row < grid_size; row++)
    {
        free(grid[row]);
    }
    free(grid);
}

int count_live_neighbors(int **grid, int grid_size, int row, int column)
{
    int live_neighbors = 0;
    int row_change, column_change;
    int neighbor_row, neighbor_column;

    for (row_change = -1; row_change <= 1; row_change++)
    {
        for (column_change = -1; column_change <= 1; column_change++)
        {
            if (row_change == 0 && column_change == 0)
            {
                continue;
            }

            neighbor_row = row + row_change;
            neighbor_column = column + column_change;

            if (neighbor_row >= 0 && neighbor_row < grid_size &&
                neighbor_column >= 0 && neighbor_column < grid_size)
            {
                live_neighbors += grid[neighbor_row][neighbor_column];
            }
        }
    }

    return live_neighbors;
}

int main(int argc, char *argv[])
{
    FILE *file_pointer;
    int grid_size, generation_count;
    int **current_grid, **next_grid;
    int **temp_grid;
    int row, column, generation;
    int live_neighbors;

    if (argc != 2)
    {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file_pointer = fopen(argv[1], "r");
    if (file_pointer == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    fscanf(file_pointer, "%d", &grid_size);
    fscanf(file_pointer, "%d", &generation_count);

    current_grid = create_grid(grid_size);
    next_grid = create_grid(grid_size);

    if (current_grid == NULL || next_grid == NULL)
    {
        if (current_grid != NULL)
        {
            free_grid(current_grid, grid_size);
        }
        if (next_grid != NULL)
        {
            free_grid(next_grid, grid_size);
        }
        fclose(file_pointer);
        return 1;
    }

    // for reading initial grid :
    for (row = 0; row < grid_size; row++)
    {
        for (column = 0; column < grid_size; column++)
        {
            fscanf(file_pointer, "%d", &current_grid[row][column]);
        }
    }

    fclose(file_pointer);

    // for each generation :
    for (generation = 0; generation < generation_count; generation++)
    {
        for (row = 0; row < grid_size; row++)
        {
            for (column = 0; column < grid_size; column++)
            {
                live_neighbors = count_live_neighbors(current_grid, grid_size, row, column);

                if (current_grid[row][column] == 1)
                {
                    if (live_neighbors == 2 || live_neighbors == 3)
                    {
                        next_grid[row][column] = 1;
                    }
                    else
                    {
                        next_grid[row][column] = 0;
                    }
                }
                else
                {
                    if (live_neighbors == 3)
                    {
                        next_grid[row][column] = 1;
                    }
                    else
                    {
                        next_grid[row][column] = 0;
                    }
                }
            }
        }

        // for swapping both grids :
        temp_grid = current_grid;
        current_grid = next_grid;
        next_grid = temp_grid;
    }

    // for printing final grid :
    for (row = 0; row < grid_size; row++)
    {
        for (column = 0; column < grid_size; column++)
        {
            printf("%d ", current_grid[row][column]);
        }
        printf("\n");
    }

    // for freeing both grids :
    free_grid(current_grid, grid_size);
    free_grid(next_grid, grid_size);

    return 0;
}
