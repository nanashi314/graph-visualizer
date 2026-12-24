#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include "stack.h"

typedef struct {
    Stack in_stack;
    Stack out_stack;
} Queue;

void queue_init(Queue *q);
bool queue_is_empty(const Queue *q);
bool enqueue(Queue *q, int val);
int dequeue(Queue *q);

#endif

