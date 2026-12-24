#include "stack.h"

void stack_init(Stack *s) {
	s->top = -1;
}

bool stack_is_empty(const Stack *s) {
	return s->top == -1;
}

bool stack_push(Stack *s, int value) {
	if (s->top >= STACK_SIZE - 1) {
		return false;
	}
	s->data[++(s->top)] = value;
	return true;
}

int stack_pop(Stack *s) {
	if (stack_is_empty(s)) {
		return -1;
	}
	return s->data[(s->top)--];
}

bool stack_is_include_value(const Stack *s, int value) {
	for (int i = 0; i <= s->top; i++) {
		if (s->data[i] == value) {
			return true;
		}
	}
	return false;
}