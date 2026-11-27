#include <stdio.h>
#include <string.h>

int main() {
    int n, i;
    char line[50], lhs[10], arg1[10], op[5], arg2[10];

    printf("Enter the number of Three Address Code instructions: ");
    scanf("%d", &n);
    getchar(); // Clear newline from input buffer

    printf("Enter instructions (with spaces, e.g., t1 = a + b or a = t1):\n");
    for (i = 0; i < n; i++) {
        fgets(line, sizeof(line), stdin);

        // Case 1: Arithmetic operation (e.g., t1 = a + b)
        if (sscanf(line, "%s = %s %s %s", lhs, arg1, op, arg2) == 4) {
            printf("\nMOV R0, %s\n", arg1);

            if (strcmp(op, "+") == 0) {
                printf("ADD R0, %s\n", arg2);
            } else if (strcmp(op, "-") == 0) {
                printf("SUB R0, %s\n", arg2);
            } else if (strcmp(op, "*") == 0) {
                printf("MUL R0, %s\n", arg2);
            } else if (strcmp(op, "/") == 0) {
                printf("DIV R0, %s\n", arg2);
            }

            printf("MOV %s, R0\n", lhs);
        }
        // Case 2: Simple assignment (e.g., a = t1)
        else if (sscanf(line, "%s = %s", lhs, arg1) == 2) {
            printf("\nMOV R0, %s\n", arg1);
            printf("MOV %s, R0\n", lhs);
        } else {
            printf("\nInvalid format! Enter with spaces like: t1 = a + b\n");
        }
    }

    return 0;
}
