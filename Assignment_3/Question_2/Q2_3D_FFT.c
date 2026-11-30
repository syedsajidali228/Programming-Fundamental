// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: 2

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// now below code use for turn 3D point into one flat place :
int flat(int x, int y, int z, int N) {
    return (z * N + y) * N + x;
}

// now below code use for do 1D fft on one line :
void fft1D(float *real, float *imag, int N) {
    int pos;
    int swap_pos;
    int bit;
    int len;
    int half;
    int start;
    int pair;
    float temp_real;
    float temp_imag;
    float tw_real;
    float tw_imag;
    float up_real;
    float up_imag;
    float low_real;
    float low_imag;
    double angle;

// now below code use for arrange values in bit reverse order :
    swap_pos = 0;
    for (pos = 1; pos < N; pos++) {
        bit = N / 2;
        while (swap_pos >= bit && bit > 0) {
            swap_pos = swap_pos - bit;
            bit = bit / 2;
        }
        swap_pos = swap_pos + bit;

        if (pos < swap_pos) {
            temp_real = real[pos];
            real[pos] = real[swap_pos];
            real[swap_pos] = temp_real;

            temp_imag = imag[pos];
            imag[pos] = imag[swap_pos];
            imag[swap_pos] = temp_imag;
        }
    }

// now below code use for do fft stage by stage :
    for (len = 2; len <= N; len = len * 2) {
        half = len / 2;

        for (start = 0; start < N; start = start + len) {
            for (pair = 0; pair < half; pair++) {
                angle = -2.0 * PI * pair / len;
                tw_real = (float)cos(angle);
                tw_imag = (float)sin(angle);

                up_real = real[start + pair];
                up_imag = imag[start + pair];
                low_real = tw_real * real[start + pair + half] - tw_imag * imag[start + pair + half];
                low_imag = tw_real * imag[start + pair + half] + tw_imag * real[start + pair + half];

                real[start + pair] = up_real + low_real;
                imag[start + pair] = up_imag + low_imag;
                real[start + pair + half] = up_real - low_real;
                imag[start + pair + half] = up_imag - low_imag;
            }
        }
    }
}

// now below code use for do 2D fft on one sheet :
void fft2D(float **real_sheet, float **imag_sheet, int N) {
    int row;
    int col;
    float *col_real;
    float *col_imag;

// now below code use for fft on all rows first :
    for (row = 0; row < N; row++)
        fft1D(real_sheet[row], imag_sheet[row], N);

    col_real = (float *)malloc(N * sizeof(float));
    col_imag = (float *)malloc(N * sizeof(float));
    if (col_real == NULL || col_imag == NULL) {
        printf("Memory allocation failed\n");
        free(col_real);
        free(col_imag);
        exit(1);
    }

// now below code use for fft on all columns after rows :
    for (col = 0; col < N; col++) {
        for (row = 0; row < N; row++) {
            col_real[row] = real_sheet[row][col];
            col_imag[row] = imag_sheet[row][col];
        }

        fft1D(col_real, col_imag, N);

        for (row = 0; row < N; row++) {
            real_sheet[row][col] = col_real[row];
            imag_sheet[row][col] = col_imag[row];
        }
    }

    free(col_real);
    free(col_imag);
}

// now below code use for start main work of 3D fft :
int main(int argc, char **argv) {
    FILE *file;
    char *file_name = "grid3d.txt";
    int N;
    int check;
    int x;
    int y;
    int z;
    int error = 0;
    float *real = NULL;
    float *imag = NULL;
    float *new_real = NULL;
    float *new_imag = NULL;
    float **real_rows = NULL;
    float **imag_rows = NULL;
    float **new_rows = NULL;
    float **new_imag_rows = NULL;
    float real_part;
    float imag_part;
    float mag;

// now below code use for take file name if user give it :
    if (argc > 1)
        file_name = argv[1];

    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Could not open %s\n", file_name);
        return 1;
    }

// now below code use for read N and check it is power of two :
    if (fscanf(file, "%d", &N) != 1 || N < 1) {
        printf("Bad N\n");
        fclose(file);
        return 1;
    }

    check = N;
    while (check > 1) {
        if (check % 2 != 0) {
            printf("N must be a power of two\n");
            fclose(file);
            return 1;
        }
        check = check / 2;
    }

// now below code use for give memory to all flat arrays :
    real = (float *)calloc(N * N * N, sizeof(float));
    imag = (float *)calloc(N * N * N, sizeof(float));
    new_real = (float *)calloc(N * N * N, sizeof(float));
    new_imag = (float *)calloc(N * N * N, sizeof(float));
    real_rows = (float **)malloc(N * N * sizeof(float *));
    imag_rows = (float **)malloc(N * N * sizeof(float *));
    new_rows = (float **)malloc(N * N * sizeof(float *));
    new_imag_rows = (float **)malloc(N * N * sizeof(float *));

    if (real == NULL || imag == NULL || new_real == NULL || new_imag == NULL ||
        real_rows == NULL || imag_rows == NULL || new_rows == NULL || new_imag_rows == NULL) {
        printf("Memory allocation failed\n");
        error = 1;
        goto finish;
    }

// now below code use for read all values from file :
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                if (fscanf(file, "%f", &real[flat(x, y, z, N)]) != 1) {
                    printf("Bad grid data\n");
                    error = 1;
                    goto finish;
                }
            }
        }
    }

// now below code use for map flat array to sheet row pointers :
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            real_rows[z * N + y] = &real[(z * N + y) * N];
            imag_rows[z * N + y] = &imag[(z * N + y) * N];
        }
    }

// now below code use for do 2D fft on every z sheet :
    for (z = 0; z < N; z++)
        fft2D(&real_rows[z * N], &imag_rows[z * N], N);

// now below code use for swap x and z by making new array :
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                new_real[flat(x, y, z, N)] = real[flat(z, y, x, N)];
                new_imag[flat(x, y, z, N)] = imag[flat(z, y, x, N)];
            }
        }
    }

// now below code use for map new array to row pointers :
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            new_rows[z * N + y] = &new_real[(z * N + y) * N];
            new_imag_rows[z * N + y] = &new_imag[(z * N + y) * N];
        }
    }

// now below code use for do last 1D fft after transpose :
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++)
            fft1D(new_rows[z * N + y], new_imag_rows[z * N + y], N);
    }

// now below code use for print magnitude of z zero sheet :
    printf("Magnitude at z = 0:\n");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            real_part = new_real[flat(0, y, x, N)];
            imag_part = new_imag[flat(0, y, x, N)];
            mag = (float)sqrt(real_part * real_part + imag_part * imag_part);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

finish:
// now below code use for free all memory and close file :
    free(real);
    free(imag);
    free(new_real);
    free(new_imag);
    free(real_rows);
    free(imag_rows);
    free(new_rows);
    free(new_imag_rows);
    fclose(file);
    return error;
}
