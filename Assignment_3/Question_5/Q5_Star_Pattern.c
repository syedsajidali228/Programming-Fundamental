// This program prints the Q5 5-pointed star pattern for odd values of S >= 3.
// Total width is 4*S-3, total height is 3*S-2, and the centre column is 2*S-2.
// It has a top point, upper diagonal sides, horizontal arms of S stars, an inward waist, and two lower legs.

// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q5 - STAR PATTERN

#include <stdio.h>

int main(void)
{
    int S, row, col, draw;
    int row_count, col_count, middle;

    printf("Enter S: ");
    scanf("%d", &S);

    if (S < 3 || S % 2 == 0)
    {
        printf("Error: S must be an odd number greater than or equal to 3.\n");
        return 1;
    }

    row_count = 3 * S - 2;
    col_count = 4 * S - 3;
    middle = 2 * S - 2;

    for (row = 0; row < row_count; row++)
    {
        for (col = 0; col < col_count; col++)
        {
            draw = 0;

            // Top point and upper diagonal sides
            if (row < S - 1)
            {
                if (col == middle - row || col == middle + row)
                {
                    draw = 1;
                }
            }
            // Horizontal arms
            else if (row == S - 1)
            {
                if (col < S || col >= 3 * S - 3)
                {
                    draw = 1;
                }
            }
            // Inward waist
            else if (row <= 2 * S - 2)
            {
                int k = row - (S - 1);
                if (col == k || col == (col_count - 1) - k)
                {
                    draw = 1;
                }
            }
            // Lower legs
            else
            {
                int k = row - (2 * S - 2);
                int outer_left = (S - 1) - k;
                int outer_right = (3 * S - 3) + k;
                if (col == outer_left || col == outer_right)
                {
                    draw = 1;
                }
                if (k < S - 1)
                {
                    int inner_left = middle - (2 * k - 1);
                    int inner_right = middle + (2 * k - 1);
                    if (col == inner_left || col == inner_right)
                    {
                        draw = 1;
                    }
                }
            }

            if (draw)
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
