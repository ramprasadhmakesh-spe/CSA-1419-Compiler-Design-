
#include <stdio.h>

int main() {
    int c, whitespace = 0, newline = 0;

    printf("Enter text (press Ctrl+D on Linux/macOS or Ctrl+Z then Enter on Windows to finish):\n");

    while ((c = getchar()) != EOF) {
        if (c == ' ' || c == '\t' || c == '\r')
            whitespace++;
        else if (c == '\n') {
            whitespace++;
            newline++;
        }
    }

    printf("Whitespace characters: %d\n", whitespace);
    printf("Newline characters: %d\n", newline);

    return 0;
}
