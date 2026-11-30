#include "sort.h"
#include <stdlib.h>

/* Поменять местами числа в двух узлах */
static void swap_values(Node *first, Node *second)
{
    int temp = first->value;
    first->value = second->value;
    second->value = temp;
}

/*
 * Пузырёк: идём по списку и меняем местами соседей, если они стоят
 * не по порядку. После каждого прохода самое большое число из
 * оставшихся оказывается в конце, поэтому конец сдвигаем влево.
 * Если за проход обменов не было, список уже отсортирован.
 */
void bubble_sort(Deque *deque)
{
    Node *end = NULL;   /* всё правее end уже на своих местах */
    int changed = 1;

    if (deque->size < 2) {
        return;
    }
    while (changed) {
        changed = 0;
        Node *node = deque->front;
        while (node->next != end) {
            if (node->value > node->next->value) {
                swap_values(node, node->next);
                changed = 1;
            }
            node = node->next;
        }
        end = node;
    }
}

/*
 * Просеивание вниз: у элемента с номером root есть дети 2*root+1 и 2*root+2.
 * Если кто-то из детей больше, меняем и спускаемся ниже.
 * nodes[i] хранит ссылку на i-й узел дека, поэтому доступ по номеру быстрый.
 */
static void sift_down(Node **nodes, size_t root, size_t count)
{
    while (2 * root + 1 < count) {
        size_t child = 2 * root + 1;
        if (child + 1 < count && nodes[child + 1]->value > nodes[child]->value) {
            child++;    /* правый ребёнок больше левого */
        }
        if (nodes[root]->value >= nodes[child]->value) {
            break;
        }
        swap_values(nodes[root], nodes[child]);
        root = child;
    }
}

/*
 * Пирамидальная сортировка.
 * В списке нельзя быстро взять i-й элемент, поэтому сначала один раз
 * запоминаем ссылки на все узлы в массиве. Сами числа по-прежнему
 * сортируются в деке.
 */
int heap_sort(Deque *deque)
{
    size_t n = deque->size;
    if (n < 2) {
        return 1;
    }
    Node **nodes = malloc(n * sizeof(Node *));
    if (nodes == NULL) {
        return 0;
    }
    Node *node = deque->front;
    for (size_t i = 0; i < n; i++) {
        nodes[i] = node;
        node = node->next;
    }

    /* 1. Строим кучу: наибольшее число окажется в начале */
    for (size_t i = n / 2; i > 0; i--) {
        sift_down(nodes, i - 1, n);
    }
    /* 2. Переносим наибольшее в конец и чиним кучу без него */
    for (size_t count = n; count > 1; count--) {
        swap_values(nodes[0], nodes[count - 1]);
        sift_down(nodes, 0, count - 1);
    }
    free(nodes);
    return 1;
}
