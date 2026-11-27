#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char stack[50];
int top = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    if (top == -1) return -1;
    return stack[top--];
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

void infixToPostfix(char* infix, char* postfix) {
    int i, j = 0;
    char ch;
    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];
        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while ((ch = pop()) != '(') {
                postfix[j++] = ch;
            }
        } else {
            while (top != -1 && precedence(stack[top]) >= precedence(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }
    while (top != -1) {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
}

void generateTAC(char lhs, char* postfix) {
    char evalStack[50][10];
    int evalTop = -1;
    int tempCount = 1;
    char op1[10], op2[10], tempVar[10];

    printf("\nThree Address Code:\n");
    for (int i = 0; postfix[i] != '\0'; i++) {
        if (isalnum(postfix[i])) {
            char operand[2] = {postfix[i], '\0'};
            strcpy(evalStack[++evalTop], operand);
        } else {
            strcpy(op2, evalStack[evalTop--]);
            strcpy(op1, evalStack[evalTop--]);
            sprintf(tempVar, "t%d", tempCount++);
            printf("%s = %s %c %s\n", tempVar, op1, postfix[i], op2);
            strcpy(evalStack[++evalTop], tempVar);
        }
    }
    printf("%c = %s\n", lhs, evalStack[evalTop]);
}

int main() {
    char expr[50], rhs[50], postfix[50];
    printf("Enter an assignment expression (e.g., a=b+c*d): ");
    scanf("%s", expr);

    char lhs = expr[0];
    strcpy(rhs, expr + 2); // Skip 'a='

    infixToPostfix(rhs, postfix);
    generateTAC(lhs, postfix);

    return 0;
}
