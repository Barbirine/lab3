#include "sort.h"

/*
 * Сортировка пузырьком.
 * Идём по списку и сравниваем соседей. Если левый больше правого,
 * меняем их числа местами. После каждого прохода самое большое число
 * оказывается в конце, поэтому каждый следующий проход короче.
 * Если за проход не было ни одного обмена, ряд уже отсортирован.
 */
void bubble_sort(Deque *deque)
{
    int n = deque->size;
    int swapped = 1;                      /* были ли обмены за проход */

    for (int i = 0; i < n - 1 && swapped; i++) {
        swapped = 0;
        Node *node = deque->front;
        for (int j = 0; j < n - 1 - i; j++) {
            if (node->value > node->next->value) {
                int temp = node->value;           /* меняем числа через третью переменную */
                node->value = node->next->value;
                node->next->value = temp;
                swapped = 1;
            }
            node = node->next;
        }
    }
}

/*
 * Просеивание вниз (нужно для пирамидальной сортировки).
 * Элементы дека считаем пронумерованными: 0, 1, 2, ...
 * У элемента с номером root два «ребёнка»: 2*root+1 и 2*root+2.
 * Если кто-то из детей больше, меняем его с родителем и спускаемся ниже.
 * count - сколько первых элементов дека сейчас считается кучей.
 */
void sift_down(Deque *deque, int root, int count)
{
    while (2 * root + 1 < count) {
        int child = 2 * root + 1;                  /* номер левого ребёнка */
        Node *parent_node = node_at(deque, root);  /* находим узлы по номерам */
        Node *child_node = node_at(deque, child);

        if (child + 1 < count) {
            Node *right_node = child_node->next;   /* правый ребёнок стоит сразу за левым */
            if (right_node->value > child_node->value) {
                child = child + 1;
                child_node = right_node;           /* правый ребёнок больше */
            }
        }
        if (parent_node->value >= child_node->value) {
            break;                                 /* родитель на своём месте */
        }
        int temp = parent_node->value;             /* меняем числа местами */
        parent_node->value = child_node->value;
        child_node->value = temp;
        root = child;                              /* идём дальше вниз */
    }
}

/*
 * Пирамидальная сортировка прямо в деке.
 * 1) строим кучу: наибольшее число оказывается в начале дека;
 * 2) переносим наибольшее в конец, куча становится короче на один элемент,
 *    новое первое число просеиваем вниз. Повторяем.
 */
void heap_sort(Deque *deque)
{
    int n = deque->size;

    /* 1. строим кучу */
    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_down(deque, i, n);
    }
    /* 2. по очереди переносим наибольшее в конец */
    for (int count = n; count > 1; count--) {
        Node *first = deque->front;
        Node *last = node_at(deque, count - 1);   /* последний элемент кучи */
        int temp = first->value;
        first->value = last->value;
        last->value = temp;
        sift_down(deque, 0, count - 1);
    }
}
