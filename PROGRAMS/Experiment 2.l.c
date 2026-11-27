
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char s[500];
    int i = 0, n;

    printf("Enter a line:\n");
    fgets(s, sizeof(s), stdin);

    while (isspace((unsigned char)s[i]))
        i++;

    n = strlen(s);

    if (s[i] == '/' && s[i+1] == '/') {
        printf("Single-line comment\n");
    }
    else if (s[i] == '/' && s[i+1] == '*') {
        if (strstr(s + i + 2, "*/"))
            printf("Multi-line comment\n");
        else
            printf("Multi-line comment (opening delimiter found; closing delimiter not found on this line)\n");
    }
    else {
        printf("Not a comment\n");
    }

    return 0;
}
