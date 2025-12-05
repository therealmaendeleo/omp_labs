#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <omp.h>

int get_max_item(int *array, int *size);
void print_array(int *array, int *size);

void main()
{
    int size = 10;
    int vector[size];

    srand(time(NULL));

    for (int i = 0; i < size; i++)
        vector[i] = rand() % 100;

    printf("vector items: ");
    print_array(vector, &size);

    printf("max item: %d\n", get_max_item(vector, &size));
}

void print_array(int *array, int *size)
{
    for (int i = 0; i < *size; i++)
        printf("%d ", array[i]);
    printf("\n");
}

int get_max_item(int *array, int *size)
{
    int max_item = INT_MIN;
    int num_threads = omp_get_num_threads();
    int chunk_size = (int) *size / num_threads;

    #pragma omp parallel for schedule(static, chunk_size) reduction(max : max_item)
    for (int i = 0; i < *size; i++)
        if (array[i] > max_item)
            max_item = array[i];

    return max_item;
}