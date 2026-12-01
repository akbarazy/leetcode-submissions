#include <stdlib.h>
#include <stdbool.h>

struct Node {
    char data;
    struct Node* next;
};

void push(struct Node** peek, char value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));

    if (node == NULL) {
        return;
    }

    node->data = value;
    node->next = *peek;
    *peek = node;
}

void pop(struct Node** peek) {
    if (*peek == NULL) {
        return;
    }

    struct Node* temp = *peek;
    *peek = (*peek)->next;
    free(temp);
}

bool empty(struct Node* peek) {
    return peek == NULL;
}

bool isValid(char* s) {
    struct Node* peek = NULL;

    while (*s != '\0') {
        if (
            *s == '(' ||
            *s == '{' ||
            *s == '['
        ) {
            push(&peek, *s);
        } else {
            if (empty(peek)) {
                return false;
            }

            char current = peek->data;
            pop(&peek);

            if (
                (current == '(' && *s != ')') ||
                (current == '{' && *s != '}') ||
                (current == '[' && *s != ']')
            ) {
                return false;
            }
        }

        s++;
    }

    return empty(peek);
}