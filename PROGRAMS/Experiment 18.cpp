#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10

char prod[MAX][20];
char nonTerminals[MAX];
char trailing[MAX][MAX];
int numProd, numNT = 0;

int getNTIndex(char c) {
    for (int i = 0; i < numNT; i++) {
        if (nonTerminals[i] == c) return i;
    }
    return -1;
}

void addSymbol(int ntIdx, char sym) {
    for (int i = 0; trailing[ntIdx][i] != '\0'; i++) {
        if (trailing[ntIdx][i] == sym) return;
    }
    int len = strlen(trailing[ntIdx]);
    trailing[ntIdx][len] = sym;
    trailing[ntIdx][len + 1] = '\0';
}

int isTerminal(char c) {
    return !isupper(c) && c != '\0';
}

void computeTrailing() {
    int changed = 1;

    // Step 1: Direct terminals (A -> ...a or A -> ...aB)
    for (int i = 0; i < numProd; i++) {
        int ntIdx = getNTIndex(prod[i][0]);
        int len = strlen(prod[i]);
        char last = prod[i][len - 1];
        char secondLast = (len - 2 >= 3) ? prod[i][len - 2] : '\0';

        if (isTerminal(last)) {
            addSymbol(ntIdx, last);
        } else if (isupper(last) && isTerminal(secondLast)) {
            addSymbol(ntIdx, secondLast);
        }
    }

    // Step 2: Propagate TRAILING(B) into TRAILING(A) if A -> ...B
    while (changed) {
        changed = 0;
        for (int i = 0; i < numProd; i++) {
            int ntIdxA = getNTIndex(prod[i][0]);
            int len = strlen(prod[i]);
            char last = prod[i][len - 1];

            if (isupper(last)) {
                int ntIdxB = getNTIndex(last);
                for (int k = 0; trailing[ntIdxB][k] != '\0'; k++) {
                    int prevLen = strlen(trailing[ntIdxA]);
                    addSymbol(ntIdxA, trailing[ntIdxB][k]);
                    if (strlen(trailing[ntIdxA]) > prevLen) {
                        changed = 1;
                    }
                }
            }
        }
    }
}

int main() {
    // Representing 'id' as 'i' for single-character terminal parsing
    numProd = 6;
    strcpy(prod[0], "E->E+T");
    strcpy(prod[1], "E->T");
    strcpy(prod[2], "T->T*F");
    strcpy(prod[3], "T->F");
    strcpy(prod[4], "F->(E)");
    strcpy(prod[5], "F->i"); // 'i' stands for id

    // Register unique Non-Terminals
    for (int i = 0; i < numProd; i++) {
        if (getNTIndex(prod[i][0]) == -1) {
            nonTerminals[numNT++] = prod[i][0];
        }
    }

    computeTrailing();

    printf("TRAILING Sets (Note: 'i' represents 'id'):\n");
    for (int i = 0; i < numNT; i++) {
        printf("TRAILING(%c) = { ", nonTerminals[i]);
        for (int j = 0; trailing[i][j] != '\0'; j++) {
            if (trailing[i][j] == 'i')
                printf("id ");
            else
                printf("%c ", trailing[i][j]);
        }
        printf("}\n");
    }

    return 0;
}
