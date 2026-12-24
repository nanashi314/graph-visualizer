#include "queue.h"

void queue_init(Queue *q) {
    stack_init(&q->in_stack);
    stack_init(&q->out_stack);
}

bool queue_is_empty(const Queue *q) {
    return stack_is_empty(&q->in_stack) && stack_is_empty(&q->out_stack);
}

bool enqueue(Queue *q, int val) {
    return stack_push(&q->in_stack, val);
}

int dequeue(Queue *q) {
    if (stack_is_empty(&q->out_stack)) {
        while (!stack_is_empty(&q->in_stack)) {
            stack_push(&q->out_stack, stack_pop(&q->in_stack));
        }
    }
    return stack_pop(&q->out_stack);
}

