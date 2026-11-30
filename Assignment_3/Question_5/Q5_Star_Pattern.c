// This program prints the Q5 star pattern.
// It has top points, upper sides, a middle bar and lower legs.
// The pattern scales with odd S.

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

    row_count = 2 * S + 1;
    col_count = 4 * S - 1;
    middle = 2 * S - 1;

    for (row = 0; row < row_count; row++)
    {
        for (col = 0; col < col_count; col++)
        {
            draw = 0;

            // check top points
            if (row == 0 && col == middle)
            {
                draw = 1;
            }

            // check upper sides
            if (row > 0 && row < S)
            {
                if (col == middle - row || col == middle + row)
                {
                    draw = 1;
                }
            }

            // check middle bar
            if (row == S)
            {
                if (col <= S - 1 || col >= 3 * S - 1)
                {
                    draw = 1;
                }
            }

            // check lower legs
            if (row > S)
            {
                int r = row - S;
                if (col == r - 1 || col == col_count - r)
                {
                    draw = 1;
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
