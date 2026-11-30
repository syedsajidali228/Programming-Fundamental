// This program prints a pentagon outline for odd values of N >= 3.
// The top point is at the centre column (column 2*(N-1)).
// Each side has length N stars, total width is 4*N-3 and height is 2*N-1.
// The upper N rows expand outward by 2 columns per row, and the lower N-1 rows taper inward to the base of N stars.

// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q4 - PENTAGON PATTERN

#include <stdio.h>

int main(void)
{
    int pattern_size, middle, current_row, current_column;
    int left_position, right_position;
    int total_width;

    printf("Enter N: ");
    scanf("%d", &pattern_size);

    if (pattern_size < 3 || pattern_size % 2 == 0)
    {
        printf("Error: N must be an odd number greater than or equal to 3.\n");
        return 1;
    }

    middle = 2 * (pattern_size - 1);
    total_width = 4 * pattern_size - 3;

    // Upper part: top point expanding outward to full width
    for (current_row = 0; current_row < pattern_size; current_row++)
    {
        left_position = middle - 2 * current_row;
        right_position = middle + 2 * current_row;

        for (current_column = 0; current_column < total_width; current_column++)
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

    // Lower part: inward-tapering sides and bottom base of N stars
    for (current_row = 1; current_row < pattern_size; current_row++)
    {
        left_position = current_row;
        right_position = (total_width - 1) - current_row;

        for (current_column = 0; current_column < total_width; current_column++)
        {
            if (current_row == pattern_size - 1)
            {
                if (current_column >= left_position && current_column <= right_position &&
                    (current_column - left_position) % 2 == 0)
                {
                    printf("*");
                }
                else
                {
                    printf(" ");
                }
            }
            else if (current_column == left_position || current_column == right_position)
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
