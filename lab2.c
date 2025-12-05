#include <omp.h>
#include <stdio.h>

// void main()
// {
//     printf("Sequential area 1\n");
//     #pragma omp parallel
//     {
//         printf("Parallel area\n");
//     }
//     printf("Sequential area 2\n");
// }

// void main()
// {
//     int count = 0;
//     #pragma omp parallel reduction (+: count)
//     {
//         count++;
//         // printf("Current value of count: %d\n", count);
//     }
//     printf("Total threads count: %d\n", count);
// }

// void main()
// {
//     omp_set_num_threads(2);
//     #pragma omp parallel num_threads(3)
//     {
//         printf("Parallel area 1\n");
//     }
//     #pragma omp parallel
//     {
//         printf("Sequential area 2\n");
//     }
// }

// void main()
// {
//     printf("Value of OMP_DYNAMIC: %d\n", omp_get_dynamic());
//     omp_set_dynamic(0);
//     printf("Value of OMP_DYNAMIC: %d\n", omp_get_dynamic());
//     #pragma omp parallel num_threads(20)
//     {
//         #pragma omp master
//         {
//             printf("Parallel area, %d threads\n", omp_get_num_threads());
//         }
//     }
// }

// int main(int argc, char *argv[])
// {
//     int n;
//     int count = 0;
//     omp_set_nested(1);
//     #pragma omp parallel private(n)
//     {
//         n = omp_get_thread_num();
//         #pragma omp parallel
//         {
//             printf("Part 1, thread %d - %d\n", n, omp_get_thread_num());
//             count++;
//         }
//     }
//     printf("count = %d\n", count);
//     omp_set_nested(0);
//     #pragma omp parallel private(n)
//     {
//         n = omp_get_thread_num();
//         #pragma omp parallel
//         {
//             printf("Part 2, thread %d - %d\n", n, omp_get_thread_num());
//         }
//     }
// }

// void mode(void)
// {
//     if (omp_in_parallel())
//         printf("Parallel area\n");
//     else
//         printf("Sequential area\n");
// }
// void main()
// {
//     mode();
//     #pragma omp parallel
//     {
//         #pragma omp master
//         {
//             mode();
//         }
//     }
// }

// void main()
// {
//     #pragma omp parallel
//     {
//         printf("Message 1\n");
//         #pragma omp single
//         {
//             printf("One thread\n");
//         }
//         printf("Message 2\n");
//     }
// }

// void main()
// {
//     int n;
//     #pragma omp parallel private(n)
//     {
//         n = omp_get_thread_num();
//         printf("Value of n (start): %d\n", n);
//         #pragma omp single copyprivate(n)
//         {
//             n = 100;
//         }
//         printf("Value of n (end): %d\n", n);
//     }
// }

// void main()
// {
//     int n;
//     #pragma omp parallel private(n)
//     {
//         n = 1;
//         #pragma omp master
//         {
//             n = 2;
//         }
//         printf("First value of n: %d\n", n);
//         #pragma omp barrier
//         #pragma omp master
//         {
//             n = 3;
//         }
//         printf("Second value of n: %d\n", n);
//     }
// }


// вопрос 1
// void main() {
//     int max_threads = 0;
//     #pragma omp parallel
//     {
//         #pragma omp atomic
//         max_threads++;
//     }
//     printf("Max threads num: %d\n", max_threads);
// }


// вопрос 3
// void main() {
//     int num_procs = omp_get_num_procs();
//     printf("Processors available: %d\n", num_procs);

//     omp_set_num_threads(num_procs);

//     #pragma omp parallel
//     {
//         printf("Thread %d from %d works on processor\n", omp_get_thread_num(), num_procs);
//     }
// }


// вопрос 4
void main() {
    // Разрешить вложенные параллельные области
    omp_set_nested(1);

    printf("Nesting permitted:\n");
    #pragma omp parallel num_threads(2)
    {
        int tid1 = omp_get_thread_num();
        #pragma omp parallel num_threads(2)
        {
            int tid2 = omp_get_thread_num();
            #pragma omp parallel num_threads(2)
            {
                int tid3 = omp_get_thread_num();
                printf("Thread: %d-%d-%d\n", tid1, tid2, tid3);
            }
        }
    }

    // Запретить вложенные параллельные области
    omp_set_nested(0);

    printf("\nNesting forbidden:\n");
    #pragma omp parallel num_threads(2)
    {
        int tid1 = omp_get_thread_num();
        #pragma omp parallel num_threads(2)
        {
            int tid2 = omp_get_thread_num();
            #pragma omp parallel num_threads(2)
            {
                int tid3 = omp_get_thread_num();
                printf("Thread: %d-%d-%d\n", tid1, tid2, tid3);
            }
        }
    }
}