#include <stdio.h>
#include <omp.h>
#include <unistd.h>

// void main()
// {
//     #pragma omp parallel
//     {
//         printf("Сообщение 1\n");
//         printf("Сообщение 2\n");
//     #pragma omp barrier
//         printf("Сообщение 3\n");
//     }
// }

// void main()
// {
//     int i, n;
//     #pragma omp parallel private(i, n)
//     {
//         n = omp_get_thread_num();
//         #pragma omp for ordered
//         for (i = 0; i < 5; i++)
//         {
//             printf("Нить %d, итерация %d\n", n, i);
//             #pragma omp ordered
//             {
//                 printf("ordered: Нить %d, итерация %d\n", n, i);
//             }
//         }
//     }
// }

// void main()
// {
//     int n;
//     #pragma omp parallel
//     {
//         #pragma omp critical
//         {
//             n = omp_get_thread_num();
//             printf("Нить %d\n", n);
//         }
//     }
// }

// void main()
// {
//     int count = 0;
//     #pragma omp parallel
//     {
//         #pragma omp atomic
//         count++;
//     }
//     printf("Число нитей: %d\n", count);
// }

// omp_lock_t lock;

// void main()
// {
//     int n;
//     omp_init_lock(&lock);

//     #pragma omp parallel private(n)
//     {
//         n = omp_get_thread_num();
//         omp_set_lock(&lock);
//         printf("Начало закрытой секции, нить %d\n", n);
//         sleep(5);
//         printf("Конец закрытой секции, нить %d\n", n);
//         omp_unset_lock(&lock);
//     }
//     omp_destroy_lock(&lock);
// }

void main()
{
    omp_lock_t lock;
    int n;
    omp_init_lock(&lock);
    
    #pragma omp parallel private(n)
    {
        n = omp_get_thread_num();
        while (!omp_test_lock(&lock))
        {
            printf("Секция закрыта, нить %d\n", n);
            sleep(2);
        }
        printf("Начало закрытой секции, нить %d\n", n);
        sleep(5);
        printf("Конец закрытой секции, нить %d\n", n);
        omp_unset_lock(&lock);
    }
    omp_destroy_lock(&lock);
}
