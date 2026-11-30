#ifndef SORT_H
#define SORT_H

#include "deque.h"

/* Сортировка пузырьком. Меняет числа местами прямо в деке. */
void bubble_sort(Deque *deque);

/* Пирамидальная сортировка. Возвращает 1 при успехе, 0 если не хватило памяти. */
int heap_sort(Deque *deque);

#endif
