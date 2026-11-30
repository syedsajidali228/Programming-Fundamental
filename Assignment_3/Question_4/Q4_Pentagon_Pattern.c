// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 4

// small note about pattern: it make pentagon for odd N.
// top point sit in middle. one side take N stars.
// full wide is 4N-3 and full tall is 2N-1. middle is at column 2N-2.

#include <stdio.h>

// now below code use for start main work of pentagon :
int main() {
    int num;
    int row;
    int space;

// now below code use for take odd number from user :
    printf("Enter N: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid input\n");
        return 1;
    }

// now below code use for check number is odd and big enough :
    if (num < 3 || num % 2 == 0) {
        printf("N must be an odd number >= 3\n");
        return 1;
    }

// now below code use for print top half of pentagon :
    for (row = 0; row < num; row++) {
        for (space = 0; space < 2 * (num - 1 - row); space++)
            printf(" ");

        printf("*");

        if (row > 0) {
            for (space = 0; space < 4 * row - 1; space++)
                printf(" ");
            printf("*");
        }

        printf("\n");
    }

// now below code use for print bottom half of pentagon :
    for (row = 1; row < num; row++) {
        for (space = 0; space < row; space++)
            printf(" ");

        printf("*");

        if (row == num - 1) {
            for (space = 1; space < num; space++)
                printf(" *");
        } else {
            for (space = 0; space < 4 * num - 5 - 2 * row; space++)
                printf(" ");
            printf("*");
        }

        printf("\n");
    }

    return 0;
}
