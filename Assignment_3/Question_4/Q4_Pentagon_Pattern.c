// This program prints a pentagon outline.
// The top point is at the centre column.
// The upper sides expand outward.
// The lower sides remain vertical.
// The bottom row closes the shape.
// The width is 2*N+1 and the height is 2*N.

// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q4 - PENTAGON PATTERN

#include <stdio.h>

int main(void)
{
    int pattern_size, middle, current_row, current_column;
    int left_position, right_position;
    int upper_rows, lower_rows;

    printf("Enter N: ");
    scanf("%d", &pattern_size);

    if (pattern_size < 3 || pattern_size % 2 == 0)
    {
        printf("Error: N must be an odd number greater than or equal to 3.\n");
        return 1;
    }

    middle = pattern_size;
    upper_rows = pattern_size;
    lower_rows = pattern_size;

    // for upper part, expanding upper sides :
    for (current_row = 0; current_row < upper_rows; current_row++)
    {
        left_position = middle - current_row;
        right_position = middle + current_row;

        for (current_column = 0; current_column <= 2 * middle; current_column++)
        {
            if (current_column == left_position || current_column == right_position)
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    // for lower part, vertical sides and bottom closure :
    for (current_row = 0; current_row < lower_rows; current_row++)
    {
        left_position = 0;
        right_position = 2 * middle;

        for (current_column = 0; current_column <= 2 * middle; current_column++)
        {
            if (current_column == left_position || current_column == right_position)
            {
                printf("*");
            }
            else if (current_row == lower_rows - 1)
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
