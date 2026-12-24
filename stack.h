#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

#define STACK_SIZE 100

typedef struct {
	int data[STACK_SIZE];
	int top;
} Stack;

void stack_init(Stack *s);
bool stack_is_empty(const Stack *s);
bool stack_push(Stack *s, int value);
int stack_pop(Stack *s);
bool stack_is_include_value(const Stack *s, int value);

#endif