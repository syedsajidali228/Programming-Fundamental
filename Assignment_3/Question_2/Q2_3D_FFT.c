// Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q2 - 3D FFT

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void fft1D(float *real, float *imag, int N)
{
    int i, j, k, step, half;
    float angle, cos_val, sin_val, temp_real, temp_imag;

    if (N <= 0 || (N & (N - 1)) != 0)
    {
        printf("fft1D needs N to be a power of two\n");
        exit(1);
    }

    j = 0;
    for (i = 1; i < N; i++)
    {
        int bit = N >> 1;
        while (j & bit)
        {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j)
        {
            temp_real = real[i];
            real[i] = real[j];
            real[j] = temp_real;

            temp_imag = imag[i];
            imag[i] = imag[j];
            imag[j] = temp_imag;
        }
    }

    for (step = 2; step <= N; step <<= 1)
    {
        half = step >> 1;
        angle = -2.0f * 3.14159265358979323846f / step;
        for (i = 0; i < N; i += step)
        {
            cos_val = 1.0f;
            sin_val = 0.0f;
            for (k = 0; k < half; k++)
            {
                float w_real = cos_val;
                float w_imag = sin_val;
                int even_index = i + k;
                int odd_index = i + k + half;

                temp_real = w_real * real[odd_index] - w_imag * imag[odd_index];
                temp_imag = w_real * imag[odd_index] + w_imag * real[odd_index];

                real[odd_index] = real[even_index] - temp_real;
                imag[odd_index] = imag[even_index] - temp_imag;
                real[even_index] = real[even_index] + temp_real;
                imag[even_index] = imag[even_index] + temp_imag;

                float new_cos = cos_val * cos(angle) - sin_val * sin(angle);
                float new_sin = sin_val * cos(angle) + cos_val * sin(angle);
                cos_val = new_cos;
                sin_val = new_sin;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int N)
{
    int i, j;

    for (i = 0; i < N; i++)
    {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    for (j = 0; j < N; j++)
    {
        float *column_real = (float *)malloc(N * sizeof(float));
        float *column_imag = (float *)malloc(N * sizeof(float));

        for (i = 0; i < N; i++)
        {
            column_real[i] = real_sheet[i][j];
            column_imag[i] = imag_sheet[i][j];
        }

        fft1D(column_real, column_imag, N);

        for (i = 0; i < N; i++)
        {
            real_sheet[i][j] = column_real[i];
            imag_sheet[i][j] = column_imag[i];
        }

        free(column_real);
        free(column_imag);
    }
}

int main(void)
{
    FILE *file_pointer;
    int N, x, y, z;

    file_pointer = fopen("grid3d.txt", "r");
    if (file_pointer == NULL)
    {
        printf("Could not open grid3d.txt\n");
        return 1;
    }

    fscanf(file_pointer, "%d", &N);

    if (N <= 0 || (N & (N - 1)) != 0)
    {
        printf("N must be a positive power of two\n");
        fclose(file_pointer);
        return 1;
    }

    float *original_real_data = (float *)malloc(N * N * N * sizeof(float));
    float *original_imag_data = (float *)malloc(N * N * N * sizeof(float));

    for (z = 0; z < N * N * N; z++)
    {
        original_imag_data[z] = 0.0f;
    }

    float ***original_real_rows = (float ***)malloc(N * sizeof(float **));
    float ***original_imag_rows = (float ***)malloc(N * sizeof(float **));

    for (z = 0; z < N; z++)
    {
        original_real_rows[z] = (float **)malloc(N * sizeof(float *));
        original_imag_rows[z] = (float **)malloc(N * sizeof(float *));
        for (y = 0; y < N; y++)
        {
            original_real_rows[z][y] = &original_real_data[(z * N + y) * N];
            original_imag_rows[z][y] = &original_imag_data[(z * N + y) * N];
        }
    }

    for (z = 0; z < N; z++)
    {
        for (y = 0; y < N; y++)
        {
            for (x = 0; x < N; x++)
            {
                fscanf(file_pointer, "%f", &original_real_data[(z * N + y) * N + x]);
            }
        }
    }

    for (z = 0; z < N; z++)
    {
        fft2D(original_real_rows[z], original_imag_rows[z], N);
    }

    float *transposed_real_data = (float *)malloc(N * N * N * sizeof(float));
    float *transposed_imag_data = (float *)malloc(N * N * N * sizeof(float));

    float ***transposed_real_rows = (float ***)malloc(N * sizeof(float **));
    float ***transposed_imag_rows = (float ***)malloc(N * sizeof(float **));

    for (z = 0; z < N; z++)
    {
        transposed_real_rows[z] = (float **)malloc(N * sizeof(float *));
        transposed_imag_rows[z] = (float **)malloc(N * sizeof(float *));
        for (y = 0; y < N; y++)
        {
            transposed_real_rows[z][y] = &transposed_real_data[(z * N + y) * N];
            transposed_imag_rows[z][y] = &transposed_imag_data[(z * N + y) * N];
        }
    }

    for (z = 0; z < N; z++)
    {
        for (y = 0; y < N; y++)
        {
            for (x = 0; x < N; x++)
            {
                transposed_real_data[(z * N + y) * N + x] = original_real_data[(x * N + y) * N + z];
                transposed_imag_data[(z * N + y) * N + x] = original_imag_data[(x * N + y) * N + z];
            }
        }
    }

    for (z = 0; z < N; z++)
    {
        for (y = 0; y < N; y++)
        {
            fft1D(transposed_real_rows[z][y], transposed_imag_rows[z][y], N);
        }
    }

    for (y = 0; y < N; y++)
    {
        for (x = 0; x < N; x++)
        {
            float real_value = transposed_real_data[(0 * N + y) * N + x];
            float imag_value = transposed_imag_data[(0 * N + y) * N + x];
            float magnitude = sqrt(real_value * real_value + imag_value * imag_value);
            printf("%f ", magnitude);
        }
        printf("\n");
    }

    free(original_real_data);
    free(original_imag_data);

    for (z = 0; z < N; z++)
    {
        free(original_real_rows[z]);
        free(original_imag_rows[z]);
    }
    free(original_real_rows);
    free(original_imag_rows);

    free(transposed_real_data);
    free(transposed_imag_data);

    for (z = 0; z < N; z++)
    {
        free(transposed_real_rows[z]);
        free(transposed_imag_rows[z]);
    }
    free(transposed_real_rows);
    free(transposed_imag_rows);

    fclose(file_pointer);
    return 0;
}
