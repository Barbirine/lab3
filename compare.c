#include "compare.h"
#include "io.h"
#include "sort.h"
#include <stdlib.h>
#include <time.h>

#define SIZES_COUNT 8
#define REPEATS 5       /* сколько раз повторяем замер для усреднения */

/* Создать файл с count случайными числами от -10000 до 10000 */
static int create_data(const char *name, int count)
{
    FILE *file = fopen(name, "w");
    if (file == NULL) {
        return 0;
    }
    int success = 1;
    for (int i = 0; i < count; i++) {
        if (fprintf(file, "%d ", rand() % 20001 - 10000) < 0) {
            success = 0;
        }
    }
    if (fputc('\n', file) == EOF) {
        success = 0;
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    return success;
}

/* Прочитать файл в дек, отсортировать и вернуть время сортировки в мс.
   Возвращает -1 при ошибке. Чтение файла в измерение не входит. */
static double measure(const char *name, int use_heap)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        return -1;
    }
    Deque deque = {0};
    int status = read_numbers(file, &deque);
    fclose(file);
    if (status != READ_OK) {
        return -1;
    }
    clock_t start = clock();
    int success = 1;
    if (use_heap) {
        success = heap_sort(&deque);
    } else {
        bubble_sort(&deque);
    }
    clock_t finish = clock();
    clear_deque(&deque);
    if (!success) {
        return -1;
    }
    return (double)(finish - start) * 1000.0 / CLOCKS_PER_SEC;
}

int compare_sorts(void)
{
    int sizes[SIZES_COUNT] = {100, 200, 400, 800, 1600, 3200, 6400, 12800};
    FILE *csv = fopen("timings.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "Не удалось создать timings.csv.\n");
        return 0;
    }
    fprintf(csv, "size,bubble_ms,heap_ms\n");
    srand(42);      /* одинаковые данные при каждом запуске */
    puts("Количество\tПузырёк, мс\tПирамидальная, мс");

    for (int i = 0; i < SIZES_COUNT; i++) {
        char name[40];
        snprintf(name, sizeof(name), "data_%d.txt", sizes[i]);
        if (!create_data(name, sizes[i])) {
            fprintf(stderr, "Не удалось создать файл %s.\n", name);
            fclose(csv);
            return 0;
        }
        double bubble_total = 0;
        double heap_total = 0;
        for (int repeat = 0; repeat < REPEATS; repeat++) {
            double bubble_time = measure(name, 0);
            double heap_time = measure(name, 1);
            if (bubble_time < 0 || heap_time < 0) {
                fprintf(stderr, "Ошибка измерения для %s.\n", name);
                fclose(csv);
                return 0;
            }
            bubble_total += bubble_time;
            heap_total += heap_time;
        }
        double bubble_avg = bubble_total / REPEATS;
        double heap_avg = heap_total / REPEATS;
        printf("%d\t\t%.4f\t\t%.4f\n", sizes[i], bubble_avg, heap_avg);
        fprintf(csv, "%d,%.4f,%.4f\n", sizes[i], bubble_avg, heap_avg);
    }
    if (fclose(csv) != 0) {
        return 0;
    }
    return 1;
}
