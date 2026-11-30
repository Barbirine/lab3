#include "deque.h"
#include <stdlib.h>

/* Добавить число в конец дека */
int push_back(Deque *deque, int value)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->prev = deque->back;
    node->next = NULL;
    if (deque->back == NULL) {
        deque->front = node;          /* дек был пустой */
    } else {
        deque->back->next = node;
    }
    deque->back = node;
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
    node->prev = NULL;
    node->next = deque->front;
    if (deque->front == NULL) {
        deque->back = node;           /* дек был пустой */
    } else {
        deque->front->prev = node;
    }
    deque->front = node;
    deque->size++;
    return 1;
}

/* Убрать число из начала дека и записать его в *value */
int pop_front(Deque *deque, int *value)
{
    Node *node = deque->front;
    if (node == NULL) {
        return 0;
    }
    *value = node->value;
    deque->front = node->next;
    if (deque->front == NULL) {
        deque->back = NULL;           /* дек стал пустым */
    } else {
        deque->front->prev = NULL;
    }
    free(node);
    deque->size--;
    return 1;
}

/* Убрать число из конца дека и записать его в *value */
int pop_back(Deque *deque, int *value)
{
    Node *node = deque->back;
    if (node == NULL) {
        return 0;
    }
    *value = node->value;
    deque->back = node->prev;
    if (deque->back == NULL) {
        deque->front = NULL;          /* дек стал пустым */
    } else {
        deque->back->next = NULL;
    }
    free(node);
    deque->size--;
    return 1;
}

/* Удалить все элементы и освободить память */
void clear_deque(Deque *deque)
{
    int value;
    while (pop_front(deque, &value)) {
    }
}
