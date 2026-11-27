#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10

char prod[MAX][20];
char nonTerminals[MAX];
char leading[MAX][MAX];
int numProd, numNT = 0;

int getNTIndex(char c) {
    for (int i = 0; i < numNT; i++) {
        if (nonTerminals[i] == c) return i;
    }
    return -1;
}

void addSymbol(int ntIdx, char sym) {
    for (int i = 0; leading[ntIdx][i] != '\0'; i++) {
        if (leading[ntIdx][i] == sym) return;
    }
    int len = strlen(leading[ntIdx]);
    leading[ntIdx][len] = sym;
    leading[ntIdx][len + 1] = '\0';
}

int isTerminal(char c) {
    return !isupper(c) && c != '\0';
}

void computeLeading() {
    int changed = 1;

    // Step 1: Direct terminals (A -> a... or A -> Ba...)
    for (int i = 0; i < numProd; i++) {
        int ntIdx = getNTIndex(prod[i][0]);
        char first = prod[i][3];  // Skip "A->"
        char second = prod[i][4];

        if (isTerminal(first)) {
            addSymbol(ntIdx, first);
        } else if (isupper(first) && isTerminal(second)) {
            addSymbol(ntIdx, second);
        }
    }

    // Step 2: Propagate LEADING(B) into LEADING(A) if A -> B...
    while (changed) {
        changed = 0;
        for (int i = 0; i < numProd; i++) {
            int ntIdxA = getNTIndex(prod[i][0]);
            char first = prod[i][3];

            if (isupper(first)) {
                int ntIdxB = getNTIndex(first);
                for (int k = 0; leading[ntIdxB][k] != '\0'; k++) {
                    int prevLen = strlen(leading[ntIdxA]);
                    addSymbol(ntIdxA, leading[ntIdxB][k]);
                    if (strlen(leading[ntIdxA]) > prevLen) {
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

    computeLeading();

    printf("LEADING Sets (Note: 'i' represents 'id'):\n");
    for (int i = 0; i < numNT; i++) {
        printf("LEADING(%c) = { ", nonTerminals[i]);
        for (int j = 0; leading[i][j] != '\0'; j++) {
            if (leading[i][j] == 'i')
                printf("id ");
            else
                printf("%c ", leading[i][j]);
        }
        printf("}\n");
    }

    return 0;
}
