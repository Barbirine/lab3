#include "compare.h"
#include "io.h"
#include "sort.h"
#include <stdlib.h>
#include <time.h>

/* Создаёт файл name, в котором count случайных чисел от -10000 до 10000 */
void create_data(char *name, int count)
{
    FILE *file = fopen(name, "w");
    if (file == NULL) {
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d ", rand() % 20001 - 10000);
    }
    fprintf(file, "\n");
    fclose(file);
}

/*
 * Читает числа из файла в новый дек, сортирует и возвращает
 * время сортировки в миллисекундах. use_heap: 1 - пирамидальная, 0 - пузырёк.
 * Если что-то не получилось, возвращает -1.
 */
double measure(char *name, int use_heap)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        return -1;
    }
    Deque deque;
    init_deque(&deque);
    int status = read_numbers(file, &deque);
    fclose(file);
    if (status != READ_OK) {
        return -1;
    }

    clock_t start = clock();            /* засекаем время */
    if (use_heap == 1) {
        heap_sort(&deque);
    } else {
        bubble_sort(&deque);
    }
    clock_t finish = clock();           /* останавливаем */

    clear_deque(&deque);
    return (double)(finish - start) * 1000 / CLOCKS_PER_SEC;   /* в миллисекундах */
}

void compare_sorts(void)
{
    int sizes[8] = {100, 200, 400, 800, 1600, 3200, 6400, 12800};

    FILE *csv = fopen("timings.csv", "w");
    if (csv == NULL) {
        printf("Не удалось создать timings.csv\n");
        return;
    }
    fprintf(csv, "size,bubble_ms,heap_ms\n");
    srand(42);      /* чтобы случайные числа были одинаковыми при каждом запуске */
    printf("Количество\tПузырёк, мс\tПирамидальная, мс\n");

    for (int i = 0; i < 8; i++) {
        char name[50];
        sprintf(name, "data_%d.txt", sizes[i]);   /* например data_100.txt */
        create_data(name, sizes[i]);

        double bubble_sum = 0;
        double heap_sum = 0;
        for (int k = 0; k < 5; k++) {             /* 5 повторов, потом среднее */
            double bubble_time = measure(name, 0);
            double heap_time = measure(name, 1);
            if (bubble_time < 0 || heap_time < 0) {
                printf("Ошибка измерения для %s\n", name);
                fclose(csv);
                return;
            }
            bubble_sum = bubble_sum + bubble_time;
            heap_sum = heap_sum + heap_time;
        }
        printf("%d\t\t%.4f\t\t%.4f\n", sizes[i], bubble_sum / 5, heap_sum / 5);
        fprintf(csv, "%d,%.4f,%.4f\n", sizes[i], bubble_sum / 5, heap_sum / 5);
    }
    fclose(csv);
}
