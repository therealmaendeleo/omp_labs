#include <stdio.h>
#include <time.h>
#include <omp.h>

void seq_scalar_mult(int *vector1, int *vector2, int *size);
void parallel_scalar_mult(int *vector1, int *vector2, int *size);
void print_array(int *array, int *size);
double get_running_time(void (*func)(int *, int *, int *), int *array1, int *array2, int *size);

void main()
{
    int size = 10;
    int vector1[size], vector2[size];

    for (int i = 0; i < size; i++)
    {
        vector1[i] = i;
        vector2[i] = size - i;
    }

    printf("vector 1: ");
    print_array(vector1, &size);
    printf("vector 2: ");
    print_array(vector2, &size);

    // printf("\nSequential multiply result:\n");
    // double seq_time = get_running_time(seq_scalar_mult, vector1, vector2, &size);
    // printf("Sequential run time: %f secs\n", seq_time);

    printf("\nParallel multiply result:\n");
    double parallel_time = get_running_time(parallel_scalar_mult, vector1, vector2, &size);
    // printf("Parallel run time: %f secs\n", parallel_time);
}

void seq_scalar_mult(int *vector1, int *vector2, int *size)
{
    int res;
    for (int i = 0; i < *size; i++)
        res = vector1[i] * vector2[i];

    printf("%d\n", res);
}

void parallel_scalar_mult(int *vector1, int *vector2, int *size)
{
    int res = 0;
    #pragma omp parallel for reduction(+ : res)
    for (int i = 0; i < *size; i++)
        res += vector1[i] * vector2[i];

    printf("%d\n", res);
}

void print_array(int *array, int *size)
{
    for (int i = 0; i < *size; i++)
        printf("%d ", array[i]);
    printf("\n");
}

double get_running_time(void (*func)(int *, int *, int *), int *array1, int *array2, int *size)
{
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    func(array1, array2, size);
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}