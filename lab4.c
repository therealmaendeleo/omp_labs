#include <stdio.h>
#include <omp.h>

// void main()
// {
//     int count, num;
//     #pragma omp parallel
//     {
//         count = omp_get_num_threads();
//         num = omp_get_thread_num();
//         if (num == 0)
//             printf("Threads total: %d\n", count);
//         else
//             printf("Thread's num %d\n", num);
//     }
// }

// void main()
// {
//     int A[10], B[10], C[10], i, n;
//     for (i = 0; i < 10; i++)
//     {
//         A[i] = i;
//         B[i] = 2 * i;
//         C[i] = 0;
//     }
//     #pragma omp parallel shared(A, B, C) private(i, n)
//     {
//         n = omp_get_thread_num();
//         #pragma omp for
//         for (i = 0; i < 10; i++)
//         {
//             C[i] = A[i] + B[i];
//             printf("Thread %d added items with num %d\n", n, i);
//         }
//     }
// }

void main()
{
    int i;
    #pragma omp parallel private(i)
    {
        #pragma omp for schedule(static)
        // #pragma omp for schedule (static, 1)
        // #pragma omp for schedule (static, 2)
        // #pragma omp for schedule (dynamic)
        // #pragma omp for schedule (dynamic, 2)
        // #pragma omp for schedule (guided)
        // #pragma omp for schedule (guided, 2)
        for (i = 0; i < 10; i++)
        {
            printf("Thread %d completed iteration %d\n", omp_get_thread_num(), i);
            sleep(1);
        }
    }
}

// void main()
// {
//     int i;
//     #pragma omp parallel private(i)
//     {
//         // #pragma omp for schedule(static, 6)
//         // #pragma omp for schedule (dynamic, 6)
//         #pragma omp for schedule (guided, 6)
//         for (i = 0; i < 200; i++)
//         {
//             printf("Thread %d completed iteration %d\n", omp_get_thread_num(), i);
//             sleep(1);
//         }
//     }
// }

// void main()
// {
//     int n;
//     #pragma omp parallel private(n)
//     {
//         n = omp_get_thread_num();
//         #pragma omp sections
//         {
//             #pragma omp section
//             {
//                 printf("1st thread, process %d\n", n);
//             }
//             #pragma omp section
//             {
//                 printf("2nd thread, process %d\n", n);
//             }
//             #pragma omp section
//             {
//                 printf("3rd thread, process %d\n", n);
//             }
//         }
//         printf("Parallel area, process %d\n", n);
//     }
// }


// void main()
// {
//     int n = 0;
//     #pragma omp parallel
//     {
//         #pragma omp sections lastprivate(n)
//         {
//             #pragma omp section
//             {
//                 n = 1;
//             }
//             #pragma omp section
//             {
//                 n = 2;
//             }
//             #pragma omp section
//             {
//                 n = 3;
//             }
//         }
//         printf("Value of n in thread %d: %d\n", omp_get_thread_num(), n);
//     }
//     printf("Value of n in sequential area: %d\n", n);
// }
