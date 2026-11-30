#ifndef DEQUE_H
#define DEQUE_H

#include <stddef.h>

/* Один элемент дека: число и ссылки на соседей */
typedef struct Node {
    int value;
    struct Node *prev;
    struct Node *next;
} Node;

/* Дек: ссылки на первый и последний элементы и количество элементов */
typedef struct Deque {
    Node *front;
    Node *back;
    size_t size;
} Deque;

/* Все функции возвращают 1 при успехе и 0 при ошибке */
int push_back(Deque *deque, int value);
int push_front(Deque *deque, int value);
int pop_front(Deque *deque, int *value);
int pop_back(Deque *deque, int *value);
void clear_deque(Deque *deque);

#endif
