#include "io.h"
#include "sort.h"
#include "compare.h"
#include <limits.h>
#include <string.h>

#define LINE_SIZE 200000   /* максимальная длина строки с числами */

/*
 * Читает одну строку из file, режет её на слова по пробелам
 * и каждое слово превращает в число.
 */
int read_numbers(FILE *file, Deque *deque)
{
    char line[LINE_SIZE];
    if (fgets(line, LINE_SIZE, file) == NULL) {
        return READ_EOF;                       /* читать больше нечего */
    }

    char *word = strtok(line, " \t\r\n");      /* первое слово */
    while (word != NULL) {
        long long number;
        char extra;
        /* %lld - читаем число, %c - если сразу за числом есть ещё символ, это мусор */
        int found = sscanf(word, "%lld%c", &number, &extra);
        if (found != 1 || number < INT_MIN || number > INT_MAX) {
            clear_deque(deque);
            return READ_ERROR;                 /* это не число или оно не влезает в int */
        }
        if (push_back(deque, (int)number) == 0) {
            clear_deque(deque);
            return READ_ERROR;                 /* не хватило памяти */
        }
        word = strtok(NULL, " \t\r\n");        /* следующее слово */
    }

    if (deque->size == 0) {
        return READ_ERROR;                     /* пустая строка */
    }
    return READ_OK;
}

/* Печатает числа дека через пробел. file - это экран (stdout) или файл. */
void print_numbers(FILE *file, Deque *deque)
{
    Node *node = deque->front;
    while (node != NULL) {
        fprintf(file, "%d ", node->value);
        node = node->next;
    }
    fprintf(file, "\n");
}

/* Пишет в result.txt исходный ряд, сортирует пузырьком, пишет отсортированный */
int process_numbers(Deque *deque)
{
    FILE *file = fopen("result.txt", "w");
    if (file == NULL) {
        return 0;
    }
    print_numbers(file, deque);      /* исходный ряд */
    bubble_sort(deque);
    print_numbers(file, deque);      /* отсортированный ряд */
    fclose(file);
    return 1;
}

/* Читает из файла две строки и печатает их на экран */
int show_file(char *name)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        return 0;
    }
    Deque first;
    Deque second;
    init_deque(&first);
    init_deque(&second);

    int status1 = read_numbers(file, &first);
    int status2 = read_numbers(file, &second);
    fclose(file);

    if (status1 != READ_OK || status2 != READ_OK) {
        clear_deque(&first);
        clear_deque(&second);
        return 0;
    }
    printf("Исходный ряд: ");
    print_numbers(stdout, &first);
    printf("Отсортированный ряд: ");
    print_numbers(stdout, &second);
    clear_deque(&first);
    clear_deque(&second);
    return 1;
}

/* Спрашивает ответ. Если первый символ '1', то повторяем */
int repeat_input(void)
{
    char answer[100];
    if (fgets(answer, 100, stdin) == NULL) {
        return 0;
    }
    return answer[0] == '1';
}

/* ./lab --file имя   или   ./lab --compare */
int run_arguments(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        if (show_file(argv[2]) == 0) {
            printf("Не удалось прочитать файл %s\n", argv[2]);
            return 1;
        }
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--compare") == 0) {
        compare_sorts();
        return 0;
    }
    printf("Запуск: ./lab  или  ./lab --file имя_файла  или  ./lab --compare\n");
    return 1;
}
