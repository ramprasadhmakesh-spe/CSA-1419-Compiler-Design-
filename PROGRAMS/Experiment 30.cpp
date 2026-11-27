
#include <stdio.h>
#include <ctype.h>

int main() {
    char str[200];
    int count = 0;

    printf("Enter a sentence: ");
    fgets(str, sizeof(str), stdin);

    for (int i = 0; str[i] != '\0'; i++) {
        char ch = tolower((unsigned char)str[i]);

        if (ch >= 'a' && ch <= 'z') {
            if (ch != 'a' && ch != 'e' &&
                ch != 'i' && ch != 'o' && ch != 'u') {
                count++;
            }
        }
    }

    printf("Number of consonants: %d\n", count);

    return 0;
}

