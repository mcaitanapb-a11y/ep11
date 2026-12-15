
#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

#define CHECKOUTS 3

// Returns the open checkout with the shortest queue.
int shortest_checkout(Queue *queues[], int open[])
{
    int shortest = -1;

    for (int i = 0; i < CHECKOUTS; i++)
    {
        if (open[i] == 1)
        {
            if (shortest == -1 || q_size(queues[i]) < q_size(queues[shortest]))
            {
                shortest = i;
            }
        }
    }

    return shortest;
}

int main(void)
{
    FILE *file = fopen("events.txt", "r");

    if (file == NULL)
    {
        fprintf(stderr, "Erro ao abrir events.txt\n");
        return 1;
    }

    Queue *queues[CHECKOUTS];
    int open[CHECKOUTS] = {1, 1, 1};

    for (int i = 0; i < CHECKOUTS; i++)
    {
        queues[i] = q_create();
    }

    char event;
    int customer;
    int checkout;

    while (fscanf(file, " %c", &event) == 1)
    {
        if (event == 'C')
        {
            fscanf(file, "%d", &customer);

            checkout = shortest_checkout(queues, open);

            q_enqueue(queues[checkout], customer);

            printf("Cliente %d -> caixa %d\n", customer, checkout);
        }

        else if (event == 'A')
        {
            for (int i = 0; i < CHECKOUTS; i++)
            {
                if (open[i] == 1 && q_size(queues[i]) > 0)
                {
                    customer = q_dequeue(queues[i]);

                    printf("Caixa %d atende %d\n", i, customer);
                }
            }
        }

        else if (event == 'F')
        {
            fscanf(file, "%d", &checkout);

            open[checkout] = 0;

            printf("Caixa %d fechado\n", checkout);

            while (q_size(queues[checkout]) > 0)
            {
                customer = q_dequeue(queues[checkout]);

                int destination = shortest_checkout(queues, open);

                q_enqueue(queues[destination], customer);

                printf("Cliente %d -> caixa %d\n", customer, destination);
            }
        }
    }

    fclose(file);

    printf("Situacao final\n");

    for (int i = 0; i < CHECKOUTS; i++)
    {
        printf("Caixa %d: ", i);

        if (open[i] == 0)
        {
            printf("fechado\n");
        }
        else if (q_size(queues[i]) == 0)
        {
            printf("vazio\n");
        }
        else
        {
            int size = q_size(queues[i]);

            for (int j = 0; j < size; j++)
            {
                customer = q_dequeue(queues[i]);

                printf("%d", customer);

                if (j < size - 1)
                {
                    printf(" ");
                }

                q_enqueue(queues[i], customer);
            }

            printf("\n");
        }
    }

    for (int i = 0; i < CHECKOUTS; i++)
    {
        q_free(queues[i]);
    }

    return 0;
}
