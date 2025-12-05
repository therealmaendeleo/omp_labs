#include <stdio.h>
#include <omp.h>

void main()
{
    #ifdef _OPENMP
    printf("%d", _OPENMP);
    #endif
}

// void main()
// {
//     omp_set_num_threads(4);
//     #pragma omp parallel
//     printf("Hello from process: %d\n", omp_get_thread_num());
// }

// void main()
// {
//     double start_time, end_time, tick;
//     start_time = omp_get_wtime();
//     tick = omp_get_wtick();
//     end_time = omp_get_wtime();
//     double elapsed = end_time - start_time;
//     printf("Program works in %lf seconds\n", elapsed);
//     printf("Timer accuracy = %lf seconds\n", tick);
//     printf("Program works in %.5e seconds\n", elapsed);
// }

// void main()
// {
//     int n = 100000000;
//     double start_time, end_time;

//     start_time = omp_get_wtime();
//     for (int i = 0; i < n; i++) {
//         omp_get_wtick();
//     }
//     end_time = omp_get_wtime();

//     double elapsed = end_time - start_time;
//     printf("%d calls of omp_get_wtick(): %f seconds\n", n, elapsed);
//     printf("Avg call time omp_get_wtick(): %f seconds\n", elapsed / n);
//     // printf("Avg call time omp_get_wtick(): %.5e seconds\n", elapsed / n);
// }