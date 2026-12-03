#include "io.h"

int main(int argc, char **argv)
{
    /* Если запустили с аргументами (--file или --compare), работаем один раз */
    if (argc > 1) {
        return run_arguments(argc, argv);
    }

    int repeat = 1;
    while (repeat == 1) {
        Deque deque;
        init_deque(&deque);

        printf("Введите целые числа через пробел: ");
        int status = read_numbers(stdin, &deque);

        if (status == READ_EOF) {
            printf("\n");
            return 0;                 /* ввод закончился (Ctrl+D) */
        }
        if (status == READ_OK) {
            printf("Исходный ряд: ");
            print_numbers(stdout, &deque);
            if (process_numbers(&deque) == 1) {
                printf("Отсортированный ряд: ");
                print_numbers(stdout, &deque);
                printf("Результат сохранён в result.txt\n");
            } else {
                printf("Ошибка записи в файл result.txt\n");
            }
        } else {
            printf("Ошибка ввода. Нужны целые числа через пробел.\n");
        }
        clear_deque(&deque);

        printf("Повторить? 1 — да, любой другой ответ — нет: ");
        repeat = repeat_input();
    }
    return 0;
}
