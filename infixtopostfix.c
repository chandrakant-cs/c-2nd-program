#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define max 100

char stack[max];
int top = -1;

void push(char c) {
    if (top == max - 1) {
        printf("stack is overflow\n");
        return;
    }
    stack[++top] = c;  // Use = instead of ==
}

char pop() {
    if (top == -1) {
        printf("stack is underflow\n");
        return '\0';  // Return a char (null char) instead of int -1
    }
    return stack[top--];
}

char peek() {
    if (top == -1) {
        return '\0';  // Return null char if stack empty
    }
    return stack[top];
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        case '(':
            return 0;
    }
    return -1;
}

int associativity(char op) {
    if (op == '^') {
        return 1;  // Right associative
    }
    return 0;  // Left associative
}

void infixTOpostfix(char infix[], char postfix[]) {
    int i, k = 0;
    char c;
    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isalnum(c)) {
            postfix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (peek() != '(' && top != -1) {
                postfix[k++] = pop();
            }
            if (peek() == '(') {
                pop();
            }
        } else {
            while (top != -1 &&
                   ((precedence(peek()) > precedence(c)) ||
                    (precedence(peek()) == precedence(c) && associativity(c) == 0))) {
                postfix[k++] = pop();
            }
            push(c);
        }
    }

    while (top != -1) {
        postfix[k++] = pop();
    }
    postfix[k] = '\0';
}

int main() {
    char infix[max], postfix[max];
    printf("Enter a valid expression: ");
    scanf("%s", infix);  // Removed ':' from format specifier

    infixTOpostfix(infix, postfix);
    printf("Postfix expression is: %s\n", postfix);  // Changed %S to %s
    return 0;
}
