
#include <stdio.h>

int main()
{
    char expr[50];
    char result;
    char op1;
    char op2;
    char oper;

    printf("Enter expression (t=a+b): ");
    scanf("%49s", expr);

    if (sscanf(expr, "%c=%c%c%c", &result, &op1, &oper, &op2) != 4)
    {
        printf("Invalid expression\n");
        return 1;
    }

    printf("\nTarget Code:\n");
    printf("MOV R0, %c\n", op1);

    switch (oper)
    {
        case '+':
            printf("ADD R0, %c\n", op2);
            break;

        case '-':
            printf("SUB R0, %c\n", op2);
            break;

        case '*':
            printf("MUL R0, %c\n", op2);
            break;

        case '/':
            printf("DIV R0, %c\n", op2);
            break;

        default:
            printf("Invalid operator\n");
            return 1;
    }

    printf("MOV %c, R0\n", result);

    return 0;
}

