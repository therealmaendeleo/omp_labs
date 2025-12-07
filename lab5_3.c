#include <stdio.h>
#include <omp.h>

double calc_pi(int precision);

void main()
{
    int N;
    double result;

    printf("-----------the number pi-----------\n");
    printf("input precision: ");
    scanf("%d", &N);

    result = calc_pi(N);
    printf("pi = %.10lf\n", result);
}

double calc_pi(int precision)
{
    double x, pi = 0;

    // #pragma omp parallel default(none) shared(precision, pi) private(x)
    #pragma omp parallel private(x)
    {
        #pragma omp for reduction(+ : pi)
        for (int i = 0; i < precision; i++)
        {
            x = (i + 0.5) / precision;
            pi += (4.0 / (1.0 + x * x)) / precision;
        }
    }
    return pi;
}