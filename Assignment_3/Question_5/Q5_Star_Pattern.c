// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 5

// small note about pattern: it make five point star for odd N.
// top point sit in middle column 2N-2. full wide is 4N-3.
// full tall is 3N-2. it have top, two arms, waist and two legs.

#include <stdio.h>

// now below code use for start main work of star :
int main() {
    int num;
    int mid;
    int row;
    int space;
    int step;
    int left;
    int right;
    int in_left;
    int in_right;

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

    mid = 2 * num - 2;

// now below code use for print top point and upper sides :
    for (row = 0; row < num - 1; row++) {
        if (row == 0) {
            for (space = 0; space < mid; space++)
                printf(" ");
            printf("*\n");
        } else {
            for (space = 0; space < mid - row; space++)
                printf(" ");
            printf("*");

            for (space = 0; space < 2 * row - 1; space++)
                printf(" ");
            printf("*\n");
        }
    }

// now below code use for print two straight arms :
    for (space = 0; space < num; space++)
        printf("*");
    for (space = 0; space < 2 * num - 3; space++)
        printf(" ");
    for (space = 0; space < num; space++)
        printf("*");
    printf("\n");

// now below code use for print waist of star :
    for (step = 1; step < num; step++) {
        for (space = 0; space < step; space++)
            printf(" ");
        printf("*");

        for (space = 0; space < 4 * num - 5 - 2 * step; space++)
            printf(" ");
        printf("*\n");
    }

// now below code use for print two legs and inner lines :
    for (step = 1; step < num; step++) {
        left = (num - 1) - step;
        right = (3 * num - 3) + step;

        for (space = 0; space < left; space++)
            printf(" ");
        printf("*");

        if (step < num - 1) {
            in_left = mid - (2 * step - 1);
            in_right = mid + (2 * step - 1);

            for (space = 0; space < in_left - left - 1; space++)
                printf(" ");
            printf("*");

            for (space = 0; space < in_right - in_left - 1; space++)
                printf(" ");
            printf("*");

            for (space = 0; space < right - in_right - 1; space++)
                printf(" ");
            printf("*");
        } else {
            for (space = 0; space < right - left - 1; space++)
                printf(" ");
            printf("*");
        }

        printf("\n");
    }

    return 0;
}
