#ifndef DEQUE_H
#define DEQUE_H

/* Один элемент дека: число и ссылки на соседей */
typedef struct Node {
    int value;
    struct Node *prev;   /* кто стоит перед ним */
    struct Node *next;   /* кто стоит за ним */
} Node;

/* Дек: первый элемент, последний элемент и сколько всего элементов */
typedef struct {
    Node *front;
    Node *back;
    int size;
} Deque;

void init_deque(Deque *deque);               /* сделать дек пустым */
int push_back(Deque *deque, int value);      /* добавить в конец: 1 - успех, 0 - ошибка */
int push_front(Deque *deque, int value);     /* добавить в начало: 1 - успех, 0 - ошибка */
int pop_front(Deque *deque);                 /* убрать из начала и вернуть число */
int pop_back(Deque *deque);                  /* убрать из конца и вернуть число */
void clear_deque(Deque *deque);              /* убрать всё и освободить память */
Node *node_at(Deque *deque, int index);      /* найти элемент по номеру (с нуля) */

#endif
