#include <stdio.h>
#include <omp.h>

void mult_matrices(int size, int matrix1[size][size], int matrix2[size][size], int result[size][size]);
void init_matrices(int size, int matrix1[size][size], int matrix2[size][size]);
void print_matrix(int size, int matrix[size][size]);

void main()
{
    int N;

    printf("-----------matrix-----------\n");
    printf("input size: ");
    scanf("%d", &N);

    int matrix1[N][N], matrix2[N][N], result[N][N];
    init_matrices(N, matrix1, matrix2);
    mult_matrices(N, matrix1, matrix2, result);

    printf("\nresult matrix:\n");
    print_matrix(N, result);
}

void mult_matrices(int size, int matrix1[size][size], int matrix2[size][size], int result[size][size])
{
    int cell_res;

    #pragma omp parallel for private(cell_res)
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