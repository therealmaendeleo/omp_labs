#include <omp.h>
#include <stdio.h>

// void main()
// {
//     int n = 1;
//     printf("n is in a sequential area (begin): %d\n", n);

//     #pragma omp parallel private(n)
//     {
//         printf("value of n in thread (on open): %d\n", n);
//         n = omp_get_thread_num();
//         printf("value of n in thread (on close): %d\n", n);
//     }
//     printf("n is in a sequential area (end): %d\n", n);
// }

// void main()
// {
//     int i, m[10];
//     printf("array at the start:\n");
//     for (i = 0; i < 10; i++)
//     {
//         m[i] = 0;
//         printf("%d\n", m[i]);
//     }
//     #pragma omp parallel shared(m)
//     {
//         m[1] = omp_get_thread_num();
//     }
//     printf("array at the end:\n");
//     for (i = 0; i < 10; i++)
//         printf("%d\n", m[i]);
// }

void main()
{
    int n=1;
    printf("n-value at the start: %d\n", n);
    #pragma omp parallel firstprivate(n)
    {
        printf("n-value in the thread %d (on open): %d\n", n, n);
        n=omp_get_thread_num();
        printf("n-value in the thread %d (on close): %d\n", n, n);
    }
    printf("n-value at the end: %d\n", n);
}


// int n;
// #pragma omp threadprivate(n)

// void main()
// {
//     int num;
//     n = 1;
//     #pragma omp parallel private(num)
//     {
//         num = omp_get_thread_num();
//         printf("n-value in the thread %d (on open): %d\n", num, n);

//         n = omp_get_thread_num();
//         printf("n-value in the thread %d (on close): %d\n", num, n);
//     }
//     printf("n-value (middle): %d\n", n);
//     #pragma omp parallel private(num)
//     {
//         num = omp_get_thread_num();
//         printf("n-value in the thread %d (one more time): %d\n", num, n);
//     }
// }


int n;
#pragma omp threadprivate(n)

void main()
{
    n = 1;
    #pragma omp parallel copyin(n)
    {
        printf("value of n: %d\n", n);
    }
}