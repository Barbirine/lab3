#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "deque.h"


#define READ_OK 1        /* числа прочитаны */
#define READ_EOF 0       /* ввод закончился, ничего не прочитано */
#define READ_ERROR -1    /* ошибка: пустая строка, не число, число не из int */
#define READ_LIMIT_ERROR -2 /* превышен лимит int */

int read_numbers(FILE *file, Deque *deque);   /* прочитать строку чисел в дек */
void print_numbers(FILE *file, Deque *deque); /* напечатать числа дека в строку */
int process_numbers(Deque *deque);            /* записать в result.txt, отсортировать, записать снова */
int show_file(char *name);                    /* показать два ряда из файла */
int repeat_input(void);                       /* спросить, повторять ли: 1 - да */
int run_arguments(int argc, char **argv);     /* запуск с аргументами */

#endif
