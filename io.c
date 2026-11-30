#include "io.h"
#include "sort.h"
#include "compare.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LINE_SIZE 1000000   /* максимальная длина строки с числами */

static char line[LINE_SIZE];

/* Пропустить остаток слишком длинной строки */
static void skip_line(FILE *file)
{
    int ch = fgetc(file);
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(file);
    }
}

int read_numbers(FILE *file, Deque *deque)
{
    if (fgets(line, LINE_SIZE, file) == NULL) {
        return READ_EOF;
    }
    /* Если в строке нет переноса и файл не кончился, строка слишком длинная */
    if (strchr(line, '\n') == NULL && !feof(file)) {
        skip_line(file);
        return READ_ERROR;
    }

    char *pos = line;
    while (1) {
        while (isspace((unsigned char)*pos)) {
            pos++;
        }
        if (*pos == '\0') {
            break;                          /* строка кончилась */
        }
        char *end;
        errno = 0;
        long number = strtol(pos, &end, 10);
        if (end == pos                      /* это не число */
            || errno == ERANGE              /* не влезло даже в long */
            || number < INT_MIN || number > INT_MAX
            || (*end != '\0' && !isspace((unsigned char)*end))) { /* например 5-3 */
            clear_deque(deque);
            return READ_ERROR;
        }
        if (!push_back(deque, (int)number)) {
            clear_deque(deque);
            return READ_ERROR;
        }
        pos = end;
    }
    if (deque->size == 0) {                 /* пустая строка */
        return READ_ERROR;
    }
    return READ_OK;
}

int print_numbers(FILE *file, const Deque *deque)
{
    Node *node = deque->front;
    while (node != NULL) {
        if (fprintf(file, "%d ", node->value) < 0) {
            return 0;
        }
        node = node->next;
    }
    return fputc('\n', file) != EOF;
}

int process_numbers(Deque *deque)
{
    FILE *file = fopen("result.txt", "w");
    if (file == NULL) {
        return 0;
    }
    int success = print_numbers(file, deque);   /* исходный ряд */
    bubble_sort(deque);
    if (!print_numbers(file, deque)) {          /* отсортированный ряд */
        success = 0;
    }
    if (fclose(file) != 0) {
        success = 0;
    }
    if (!success) {
        remove("result.txt");                   /* не оставляем битый файл */
    }
    return success;
}

int show_file(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        return 0;
    }
    Deque original = {0};
    Deque sorted = {0};
    int success = read_numbers(file, &original) == READ_OK
               && read_numbers(file, &sorted) == READ_OK;
    fclose(file);
    if (success) {
        printf("Исходный ряд: ");
        print_numbers(stdout, &original);
        printf("Отсортированный ряд: ");
        print_numbers(stdout, &sorted);
    }
    clear_deque(&original);
    clear_deque(&sorted);
    return success;
}

int repeat_input(void)
{
    char answer[100];
    if (fgets(answer, sizeof(answer), stdin) == NULL) {
        return 0;
    }
    /* Если ответ длиннее буфера, лишнее выбрасываем */
    if (strchr(answer, '\n') == NULL && !feof(stdin)) {
        skip_line(stdin);
        return 0;
    }
    return strcmp(answer, "1\n") == 0 || strcmp(answer, "1") == 0;
}

int run_arguments(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        if (show_file(argv[2])) {
            return 0;
        }
        fprintf(stderr, "Не удалось прочитать файл %s.\n", argv[2]);
        return 1;
    }
    if (argc == 2 && strcmp(argv[1], "--compare") == 0) {
        return compare_sorts() ? 0 : 1;
    }
    fprintf(stderr, "Запуск: ./lab  или  ./lab --file имя_файла  или  ./lab --compare\n");
    return 1;
}
