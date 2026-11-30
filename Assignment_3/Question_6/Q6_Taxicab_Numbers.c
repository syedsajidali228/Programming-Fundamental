// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 6

// small note: program check sums one by one and find two cube ways.
// no fixed ceiling is used. it stop when N numbers are found.

#include <stdio.h>
#include <stdlib.h>

// now below code use for start main work of taxicab numbers :
int main(int argc, char **argv) {
    unsigned long long sum;
    unsigned long long first;
    unsigned long long second;
    unsigned long long cube1;
    unsigned long long cube2;
    unsigned long long pair1_start;
    unsigned long long pair1_end;
    unsigned long long pair2_start;
    unsigned long long pair2_end;
    int need;
    int found = 0;
    int ways;

// now below code use for read N from command line :
    if (argc != 2 || atoi(argv[1]) < 1) {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    need = atoi(argv[1]);
    sum = 1;

// now below code use for keep searching until N numbers found :
    while (found < need) {
        ways = 0;

// now below code use for try all first cube values :
        for (first = 1; 2 * first * first * first <= sum; first++) {
            cube1 = first * first * first;

// now below code use for try second cube from first upward :
            for (second = first; ; second++) {
                cube2 = second * second * second;

                if (cube2 > sum - cube1)
                    break;

                if (cube1 + cube2 == sum) {
                    ways++;

// now below code use for save first and second pair :
                    if (ways == 1) {
                        pair1_start = first;
                        pair1_end = second;
                    } else if (ways == 2) {
                        pair2_start = first;
                        pair2_end = second;
                    }
                }
            }
        }

// now below code use for print taxicab number with two ways :
        if (ways >= 2) {
            found++;
            printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                   found, sum,
                   pair1_start, pair1_end,
                   pair2_start, pair2_end);
        }

        sum++;
    }

    return 0;
}
