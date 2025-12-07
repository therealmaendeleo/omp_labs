#include <stdio.h>
#include <omp.h>

int solve(int k, int N);

void main()
{
    int k, N, result;

    printf("--------------sum of numbers--------------\n");
    printf("threads count: ");
    scanf("%d", &k);
    printf("numbers count: ");
    scanf("%d", &N);
    printf("---------------\n");

    result = solve(k, N);
    printf("---------------\n");
    printf("sum = %d\n", result);
}

int solve(int k, int N)
{
    int sum = 0;
    #pragma omp parallel for reduction(+ : sum) num_threads(k)
    for (int i = 1; i <= N; i++)
    {
        sum += i;
        printf("[%d]: sum = %d\n", omp_get_thread_num(), i);
    }
    return sum;
}