
#include <stdio.h>
#include <ctype.h>

int main() {
    char s[1000], out[1000];
    int i, j = 0, block = 0;

    printf("Enter source code (finish with #):\n");

    while (fgets(s, sizeof(s), stdin)) {
        for (i = 0; s[i] && s[i] != '#'; i++) {
            if (block) {
                if (s[i] == '*' && s[i+1] == '/') {
                    block = 0;
                    i++;
                }
            }
            else if (s[i] == '/' && s[i+1] == '*') {
                block = 1;
                i++;
            }
            else if (s[i] == '/' && s[i+1] == '/') {
                break;
            }
            else if (!isspace((unsigned char)s[i])) {
                out[j++] = s[i];
            }
        }

        if (s[i] == '#')
            break;
    }

    out[j] = '\0';

    printf("\nOutput after removing spaces and comments:\n");
    printf("%s\n", out);

    return 0;
}
