
#include <stdio.h>

char input[100];
int pos = 0;

int S() {
    if (input[pos] != 'a')
        return 0;

    pos++;

    if (input[pos] == 'b') {
        pos++;
        return 1;
    }

    if (S() && input[pos] == 'b') {
        pos++;
        return 1;
    }

    return 0;
}

int main() {
    printf("Enter input string: ");
    scanf("%99s", input);

    if (S() && input[pos] == '\0')
        printf("String Accepted\n");
    else
        printf("String Rejected\n");

    return 0;
}

