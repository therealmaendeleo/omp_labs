#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define N 1000
#define MAX_INPUT_LEN 20
#define THREADS 8

void init_matrix_values(double **A, double *b);
void free_matrix(double **A);
void print_matrix(double **A, double *b_vec);
void print_solution(double *x);
void solve_sequential(double **A, double *b, double *x);
void solve_parallel(double **A, double *b, double *x, int threads_num);
void copy_original_matrices(double **A, double **A_original, double *b, double *b_original);

int main()
{
    double **A = (double **)malloc(N * sizeof(double *));
    double **A_original = (double **)malloc(N * sizeof(double *));
    for (int i = 0; i < N; i++)
    {
        A[i] = (double *)malloc(N * sizeof(double));
        A_original[i] = (double *)malloc(N * sizeof(double));
    }
    double *b = (double *)malloc(N * sizeof(double));
    double *x = (double *)calloc(N, sizeof(double));
    double *b_original = (double *)malloc(N * sizeof(double));

    int threads_num = THREADS;
    char input_buffer[MAX_INPUT_LEN];

    printf("Количество потоков для параллельной реализации [%d default]: ", THREADS);
    // Read the entire line of input
    if (fgets(input_buffer, sizeof(input_buffer), stdin) != NULL) {
        // Check if the input is just a newline character (user pressed Enter)
        if (input_buffer[0] == '\n' || input_buffer[0] == '\r') {
            threads_num = THREADS; // Assign default value
        } else {
            // Attempt to parse the input string as an integer
            int scan_result = sscanf(input_buffer, "%d", &threads_num);

            // Validate the parsed number
            // If sscanf didn't read exactly one integer OR the number is not positive
            if (scan_result != 1 || threads_num <= 0) {
                printf("Некорректный ввод. Используется значение по умолчанию: %d\n", THREADS);
                threads_num = THREADS;
            }
        }
    } else {
        // Handle error reading input (e.g., EOF)
        printf("Ошибка чтения threads_num. Используется значение по умолчанию: %d\n", THREADS);
        threads_num = THREADS;
    }
        
    srand(time(NULL));
    init_matrix_values(A_original, b_original);

    // --- ПОСЛЕДОВАТЕЛЬНАЯ РЕАЛИЗАЦИЯ ---
    copy_original_matrices(A, A_original, b, b_original);

    if (N <= 5)
        print_matrix(A, b);

    printf("Выполнение последовательного метода Гаусса...\n");
    double start_time_seq = omp_get_wtime();

    solve_sequential(A, b, x);

    double end_time_seq = omp_get_wtime();
    printf("Последовательное выполнение завершено за %f секунд.\n", end_time_seq - start_time_seq);
    if (N <= 5)
        print_solution(x);

    // --- ПАРАЛЛЕЛЬНАЯ РЕАЛИЗАЦИЯ ---
    printf("\nВыполнение параллельного метода Гаусса...\n");
    copy_original_matrices(A, A_original, b, b_original);
    for (int i = 0; i < N; i++)
        x[i] = 0.0;

    if (N <= 5)
        print_matrix(A, b);

    double start_time_par = omp_get_wtime();

    solve_parallel(A, b, x, threads_num);

    double end_time_par = omp_get_wtime();
    printf("Параллельное выполнение завершено за %f секунд.\n", end_time_par - start_time_par);
    if (N <= 5)
        print_solution(x);

    // --- Анализ эффективности ---
    printf("\n--- Анализ эффективности ---\n");
    printf("Размер матрицы: %d x %d\n", N, N);
    double time_seq = end_time_seq - start_time_seq;
    double time_par = end_time_par - start_time_par;

    if (time_par > 0 && time_seq > 0)
    {
        double speedup = time_seq / time_par;
        printf("Ускорение (Speedup): %.2f\n", speedup);
        int num_threads = 0;

        #pragma omp parallel
        {
            #pragma omp single
            num_threads = omp_get_num_threads();
        }
        if (num_threads > 0)
        {
            printf("Число потоков: %d\n", num_threads);
            printf("Эффективность (Efficiency): %.2f\n", speedup / num_threads);
        }
    }
    else
    {
        printf("Выполнение было слишком быстрым для измерения или ошибка времени.\n");
    }

    free_matrix(A);
    free(b);
    free(x);
    free_matrix(A_original);
    free(b_original);

    return 0;
}

void init_matrix_values(double **A, double *b)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            A[i][j] = (double)rand() / RAND_MAX * 100.0 + 1.0; // +1.0 для избежания нулей на диагонали
        }
        b[i] = (double)rand() / RAND_MAX * 100.0;
    }
}

void free_matrix(double **A)
{
    for (int i = 0; i < N; i++)
    {
        if (A[i])
            free(A[i]);
    }
    free(A);
}

void print_matrix(double **A, double *b_vec)
{
    printf("Исходная матрица A и вектор b:\n");
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%.2f ", A[i][j]);
        }
        printf("| %.2f\n", b_vec[i]);
    }
}

void print_solution(double *x)
{
    printf("Решение x:\n");
    for (int i = 0; i < N; i++)
    {
        printf("%.2f ", x[i]);
    }
    printf("\n");
}

void solve_sequential(double **A, double *b, double *x)
{
    // Прямой ход
    for (int k = 0; k < N; k++)
    {
        for (int i = k + 1; i < N; i++)
        {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < N; j++)
            {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    for (int i = N - 1; i >= 0; i--)
    {
        double sum = 0.0;
        for (int j = i + 1; j < N; j++)
        {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }
}

void solve_parallel(double **A, double *b, double *x, int threads_num)
{
    // Прямой ход
    for (int k = 0; k < N; k++)
    {
#       pragma omp parallel for num_threads(threads_num)
        for (int i = k + 1; i < N; i++)
        {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < N; j++)
            {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // Обратный ход
    for (int i = N - 1; i >= 0; i--)
    {
        double sum = 0.0;
        for (int j = i + 1; j < N; j++)
        {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }
}

void copy_original_matrices(double **A, double **A_original, double *b, double *b_original)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            A[i][j] = A_original[i][j];
        b[i] = b_original[i];
    }
}
