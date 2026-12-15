
#include "queue.h"

#include <stdlib.h>

struct queue_node
{
    int info;
    struct queue_node *next;
};

struct queue
{
    QueueNode *first;
    QueueNode *last;
    int size;
};

Queue *q_create(void)
{
    Queue *q = malloc(sizeof(Queue));

    q->first = NULL;
    q->last = NULL;
    q->size = 0;

    return q;
}

void q_enqueue(Queue *q, int x)
{
    QueueNode *new_node = malloc(sizeof(QueueNode));

    new_node->info = x;
    new_node->next = NULL;

    if (q->first == NULL)
    {
        q->first = new_node;
    }
    else
    {
        q->last->next = new_node;
    }

    q->last = new_node;
    q->size++;
}

int q_dequeue(Queue *q)
{
    QueueNode *aux = q->first;
    int x = aux->info;

    q->first = q->first->next;

    if (q->first == NULL)
    {
        q->last = NULL;
    }

    free(aux);
    q->size--;

    return x;
}

int q_size(Queue *q)
{
    return q->size;
}

void q_free(Queue *q)
{
    while (q->first != NULL)
    {
        q_dequeue(q);
    }

    free(q);
}
