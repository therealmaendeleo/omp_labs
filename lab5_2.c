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

    result = solve(k, N);
    printf("sum = %d\n", result);
}

int solve(int k, int N)
{
    int sum = 0;
    #pragma omp parallel for reduction(+ : sum) num_threads(k) schedule(guided, 2)
    for (int i = 1; i <= N; i++)
    {
        sum += i;
        printf("[%d]: iteration num = %-5d\n", omp_get_thread_num(), i);
    }
    return sum;
}