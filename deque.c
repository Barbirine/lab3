#include "deque.h"
#include <stdlib.h>

/* Пустой дек: ни одного элемента */
void init_deque(Deque *deque)
{
    deque->front = NULL;
    deque->back = NULL;
    deque->size = 0;
}

/* Добавить число в конец дека */
int push_back(Deque *deque, int value)
{
    Node *node = malloc(sizeof(Node));     /* просим память под новый элемент */
    if (node == NULL) {
        return 0;                          /* память не дали */
    }
    node->value = value;
    node->next = NULL;                     /* за новым элементом никого нет */
    node->prev = deque->back;              /* перед ним стоит бывший последний */

    if (deque->back == NULL) {
        deque->front = node;               /* дек был пустой: новый элемент и первый */
    } else {
        deque->back->next = node;          /* бывший последний теперь указывает на новый */
    }
    deque->back = node;                    /* новый элемент стал последним */
    deque->size++;
    return 1;
}

/* Добавить число в начало дека */
int push_front(Deque *deque, int value)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->prev = NULL;                     /* перед новым элементом никого нет */
    node->next = deque->front;             /* за ним стоит бывший первый */

    if (deque->front == NULL) {
        deque->back = node;                /* дек был пустой: новый элемент и последний */
    } else {
        deque->front->prev = node;         /* бывший первый теперь смотрит назад на новый */
    }
    deque->front = node;                   /* новый элемент стал первым */
    deque->size++;
    return 1;
}

/* Убрать первый элемент и вернуть его число (если дек пуст, вернёт 0) */
int pop_front(Deque *deque)
{
    if (deque->front == NULL) {
        return 0;
    }
    Node *node = deque->front;             /* запоминаем первый элемент */
    int value = node->value;

    deque->front = node->next;             /* первым становится второй */
    if (deque->front == NULL) {
        deque->back = NULL;                /* элементов не осталось */
    } else {
        deque->front->prev = NULL;
    }
    free(node);                            /* возвращаем память */
    deque->size--;
    return value;
}

/* Убрать последний элемент и вернуть его число (если дек пуст, вернёт 0) */
int pop_back(Deque *deque)
{
    if (deque->back == NULL) {
        return 0;
    }
    Node *node = deque->back;
    int value = node->value;

    deque->back = node->prev;              /* последним становится предпоследний */
    if (deque->back == NULL) {
        deque->front = NULL;
    } else {
        deque->back->next = NULL;
    }
    free(node);
    deque->size--;
    return value;
}

/* Убрать все элементы по одному */
void clear_deque(Deque *deque)
{
    while (deque->front != NULL) {
        pop_front(deque);
    }
}

/* Найти элемент по номеру: идём от начала и делаем index шагов вперёд */
Node *node_at(Deque *deque, int index)
{
    Node *node = deque->front;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    return node;
}
