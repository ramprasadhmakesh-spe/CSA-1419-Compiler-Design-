#include <stdio.h>

int main() {
    char op;

    printf("Enter an operator: ");
    scanf(" %c", &op);

    switch (op) {
        case '+': printf("Addition operator\n"); break;
        case '-': printf("Subtraction operator\n"); break;
        case '*': printf("Multiplication operator\n"); break;
        case '/': printf("Division operator\n"); break;
        default:  printf("Invalid operator\n");
    }

    return 0;
}
