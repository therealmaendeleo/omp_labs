#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <unistd.h>

#define NUM_THREADS 5


// Для критической секции
static omp_lock_t critical_section_lock;
static int shared_resource = 0;

// Для кастомного барьера
static omp_lock_t g_barrier_lock;
static int g_barrier_count = 0;

// --- Реализация критической секции ---

void enter_critical_section() {
    omp_set_lock(&critical_section_lock);
}

void leave_critical_section() {
    omp_unset_lock(&critical_section_lock);
}

void custom_barrier_init() {
    omp_init_lock(&g_barrier_lock);
}

void custom_barrier_destroy() {
    omp_destroy_lock(&g_barrier_lock);
}

void custom_barrier_wait(int num_total_threads) {
    // 1. Атомарно увеличиваем счетчик потоков на барьере.
    omp_set_lock(&g_barrier_lock);
    g_barrier_count++;
    omp_unset_lock(&g_barrier_lock);

    while (g_barrier_count < num_total_threads) {
        #pragma omp flush(g_barrier_count)
    }
}

void parallel_work(int num_threads) {
    int thread_id = omp_get_thread_num();

    printf("Поток %d начал работу.\n", thread_id);
    usleep(100000 * (thread_id + 1));

    enter_critical_section();
    printf("Поток %d вошел в критическую секцию.\n", thread_id);
    shared_resource++;
    printf("Поток %d увеличил общий ресурс до %d.\n", thread_id, shared_resource);
    usleep(50000);
    printf("Поток %d выходит из критической секции.\n", thread_id);
    leave_critical_section();

    #pragma omp flush(shared_resource)
    printf("Поток %d достиг барьера.\n", thread_id);

    custom_barrier_wait(num_threads);
    printf("Поток %d прошел барьер.\n", thread_id);
}


int main() {
    printf("Демонстрация с упрощенным кастомным барьером OpenMP, %d потоков.\n\n", NUM_THREADS);
    
    // Инициализация замков
    omp_init_lock(&critical_section_lock);
    custom_barrier_init();
    
    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        parallel_work(omp_get_num_threads());
    }

    omp_destroy_lock(&critical_section_lock);
    custom_barrier_destroy();

    printf("\nВсе потоки завершили работу.\n");
    printf("Итоговое значение общего ресурса: %d\n", shared_resource);

    return 0;
}
