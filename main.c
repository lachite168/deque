#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int item;
    struct Node *prev;
    struct Node *next;
};

struct Deque
{
    struct Node *first;
    struct Node *last;
};

struct Deque make_deque()
{
    struct Deque deque;
    deque.first = NULL;
    deque.last = NULL;
    return deque;
}

void delete_deque(struct Deque *deque)
{
    if (deque->first == NULL && deque->last == NULL)
    {
        return;
    }
    else
    {
        struct Node *node = deque->first;
        struct Node *next_node = deque->first->next;

        free(node);
        node = next_node;

        while (node != NULL)
        {
            next_node = node->next;
            free(node);
            node = next_node;
        }

        return;
    }
}

void deque_push_front(struct Deque *deque, int item)
{
    struct Node *node = calloc(sizeof(struct Node), 1);
    if (node == NULL)
    {
        exit(1);
        return;
    }

    node->item = item;
    node->prev = NULL;
    node->next = deque->first;

    if (deque->first == NULL)
    {
        deque->last = node;
    }
    else
    {
        deque->first->prev = node;
    }

    deque->first = node;
}

int deque_pop_front(struct Deque *deque)
{
    if (deque->first == NULL)
    {
        exit(1);
    }

    int ret = deque->first->item;
    struct Node *old_first = deque->first;
    deque->first = deque->first->next;

    if (deque->first == NULL)
    {
        deque->last = NULL;
    }
    else
    {
        deque->first->prev = NULL;
    }

    free(old_first);

    return ret;
}

void deque_push_back(struct Deque *deque, int item)
{
    struct Node *node = calloc(sizeof(struct Node), 1);
    if (node == NULL)
    {
        exit(1);
        return;
    }

    node->item = item;
    node->prev = deque->last;
    node->next = NULL;

    if (deque->last == NULL)
    {
        deque->first = node;
    }
    else
    {
        deque->last->next = node;
    }

    deque->last = node;
}

int deque_pop_back(struct Deque *deque)
{
    if (deque->last == NULL)
    {
        exit(1);
    }

    int ret = deque->last->item;
    struct Node *old_last = deque->last;
    deque->last = deque->last->prev;

    if (deque->last == NULL)
    {
        deque->first = NULL;
    }
    else
    {
        deque->last->next = NULL;
    }

    free(old_last);

    return ret;
}

int deque_length(struct Deque *deque)
{
    if (deque->first == NULL && deque->last == NULL)
    {
        return 0;
    }
    else
    {
        int ret = 1;
        struct Node *node = deque->first;

        while (node != deque->last)
        {
            ret++;
            node = node->next;
        }

        return ret;
    }
}

int deque_is_empty(struct Deque *deque)
{
    return deque->first == NULL && deque->last == NULL;
}

void deque_print(struct Deque *deque)
{
    if (deque->first == NULL)
    {
        printf("[] (empty)\n");
        return;
    }
    else
    {

        struct Node *node = deque->first;

        printf("[%d", node->item);

        node = node->next;

        while (node != NULL)
        {
            printf(", %d", node->item);
            node = node->next;
        }

        printf("]\n");

        return;
    }
}

void test()
{
    struct Deque deque = make_deque();

    deque_print(&deque);
    deque_is_empty(&deque);

    deque_push_front(&deque, 1);
    deque_print(&deque);

    deque_push_back(&deque, 2);
    deque_print(&deque);

    deque_push_front(&deque, 3);
    deque_print(&deque);

    deque_push_back(&deque, 4);
    deque_print(&deque);
    printf("%d\n", deque_length(&deque));

    printf("%d\n", deque_pop_front(&deque));
    deque_print(&deque);

    printf("%d\n", deque_pop_back(&deque));
    deque_print(&deque);
    printf("%d\n", deque_length(&deque));
    printf("%d\n", deque_is_empty(&deque));

    delete_deque(&deque);

    return;
}

void test2()
{
    struct Deque deque = make_deque();
    for (int i = 0; i < 12; i++)
    {
        deque_push_back(&deque, i);
        deque_print(&deque);
    }
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 12; j++)
        {
            switch (j % 4)
            {
            case 0:
                deque_push_front(&deque, (i + 1) * 12 + j);
                break;

            case 1:
                deque_push_back(&deque, (i + 1) * 12 + j);
                break;

            case 2:
                deque_pop_front(&deque);
                break;

            case 3:
                deque_pop_back(&deque);
                break;
            }
            deque_print(&deque);
        }
    }
    delete_deque(&deque);
}

int main(void)
{
    test();
    test2();

    return 0;
}
