#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
#include <time.h>

void mult_matrices(int t_count, int size, int matrix1[size][size], int matrix2[size][size], int result[size][size]);
void init_matrices(int size, int matrix1[size][size], int matrix2[size][size]);
void print_matrix(int size, int matrix[size][size]);

void main()
{
    int N, t_count;
    double start_time, end_time, elapsed;

    printf("-----------matrix-----------\n");
    printf("input size: ");
    scanf("%d", &N);

    printf("input threads num: ");
    scanf("%d", &t_count);

    int matrix1[N][N], matrix2[N][N], result[N][N];
    init_matrices(N, matrix1, matrix2);

    start_time = omp_get_wtime();
    mult_matrices(t_count, N, matrix1, matrix2, result);
    end_time = omp_get_wtime();

    elapsed = end_time - start_time;
    printf("\nresult matrix:\n");
    print_matrix(N, result);
    printf("elapsed time: %f s", elapsed);
}

void mult_matrices(int t_count, int size, int matrix1[size][size], int matrix2[size][size], int result[size][size])
{
    int cell_res;

    #pragma omp parallel for collapse(2) private(cell_res) num_threads(t_count)
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            cell_res = 0;
            for (int k = 0; k < size; k++)
            {
                cell_res += matrix1[i][k] * matrix2[k][j];
            }
            result[i][j] = cell_res;
        }
    }
}

void init_matrices(int size, int matrix1[size][size], int matrix2[size][size])
{
    if (size > 2)
    {
        printf("random init from 1 to 10...\n");
        srand(time(NULL));
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                matrix1[i][j] = rand() % 10 + 1;
                matrix2[i][j] = rand() % 10 + 1;
            }
        }
    }
    else
    {
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                printf("matrix1[%d][%d]: ", i, j);
                scanf("%d", &matrix1[i][j]);
            }
        }
        printf("\n");
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                printf("matrix2[%d][%d]: ", i, j);
                scanf("%d", &matrix2[i][j]);
            }
        }
    }
}

void print_matrix(int size, int matrix[size][size])
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}