
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char input[100];
int pos = 0;

void E();
void E1();
void T();
void T1();
void F();

void error() {
    printf("String Rejected\n");
    exit(0);
}

void F() {
    if (input[pos] == '(') {
        pos++;
        E();

        if (input[pos] == ')')
            pos++;
        else
            error();
    }
    else if (strncmp(input + pos, "id", 2) == 0) {
        pos += 2;
    }
    else {
        error();
    }
}

void T1() {
    if (input[pos] == '*') {
        pos++;
        F();
        T1();
    }
}

void T() {
    F();
    T1();
}

void E1() {
    if (input[pos] == '+') {
        pos++;
        T();
        E1();
    }
}

void E() {
    T();
    E1();
}

int main() {
    printf("Enter expression: ");
    scanf("%99s", input);

    E();

    if (input[pos] == '\0')
        printf("String Accepted\n");
    else
        printf("String Rejected\n");

    return 0;
}

