#include "io.h"

int main(int argc, char **argv)
{
    /* Запуск с аргументами: работаем один раз и выходим */
    if (argc > 1) {
        return run_arguments(argc, argv);
    }

    int repeat = 1;
    while (repeat) {
        Deque deque = {0};
        printf("Введите целые числа через пробел: ");
        fflush(stdout);
        int status = read_numbers(stdin, &deque);
        if (status == READ_EOF) {
            printf("\n");
            return 0;               /* ввод закончился (Ctrl+D) */
        }
        if (status == READ_OK) {
            printf("Исходный ряд: ");
            print_numbers(stdout, &deque);
            if (process_numbers(&deque)) {
                printf("Отсортированный ряд: ");
                print_numbers(stdout, &deque);
                puts("Результат сохранён в result.txt.");
            } else {
                fprintf(stderr, "Ошибка записи в файл result.txt.\n");
            }
        } else {
            fprintf(stderr, "Ошибка ввода. Нужны целые числа через пробел (от -2147483648 до 2147483647).\n");
        }
        clear_deque(&deque);
        printf("Повторить? 1 — да, любой другой ответ — нет: ");
        fflush(stdout);
        repeat = repeat_input();
    }
    return 0;
}
