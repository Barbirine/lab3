#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "deque.h"

/* Результаты read_numbers */
#define READ_OK     1    /* числа прочитаны */
#define READ_EOF    0    /* ввод закончился, ничего не прочитано */
#define READ_ERROR (-1)  /* пустая строка, не число, число не из int, мало памяти */

/* Читает одну строку с числами через пробел и кладёт числа в дек */
int read_numbers(FILE *file, Deque *deque);

/* Печатает числа дека через пробел и в конце ставит перенос строки */
int print_numbers(FILE *file, const Deque *deque);

/* Записывает ряд в result.txt, сортирует пузырьком, записывает ещё раз */
int process_numbers(Deque *deque);

/* Выводит на экран исходный и отсортированный ряды из файла */
int show_file(const char *name);

/* Спрашивает, повторять ли работу: возвращает 1, если введена "1" */
int repeat_input(void);

/* Обрабатывает запуск с аргументами (--file имя или --compare) */
int run_arguments(int argc, char **argv);

#endif
