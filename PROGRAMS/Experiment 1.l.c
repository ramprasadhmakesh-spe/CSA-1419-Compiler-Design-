#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char s[1000], token[100];
    int i = 0, j;

    printf("Enter a C statement:\n");
    fgets(s, sizeof(s), stdin);

    while (s[i]) {
        if (isspace((unsigned char)s[i])) {
            i++;
        }
        else if (s[i] == '/' && s[i+1] == '/') {
            break;
        }
        else if (s[i] == '/' && s[i+1] == '*') {
            i += 2;
            while (s[i] && !(s[i] == '*' && s[i+1] == '/'))
                i++;
            if (s[i]) i += 2;
        }
        else if (isalpha((unsigned char)s[i]) || s[i] == '_') {
            j = 0;
            while (isalnum((unsigned char)s[i]) || s[i] == '_') {
                if (j < 98) token[j++] = s[i];
                i++;
            }
            token[j] = '\0';
            printf("%s : Identifier\n", token);
        }
        else if (isdigit((unsigned char)s[i])) {
            j = 0;
            while (isdigit((unsigned char)s[i]) || s[i] == '.') {
                if (j < 98) token[j++] = s[i];
                i++;
            }
            token[j] = '\0';
            printf("%s : Constant\n", token);
        }
        else if (strchr("+-*/%=<>!&|", s[i])) {
            printf("%c : Operator\n", s[i]);
            i++;
        }
        else {
            printf("%c : Special symbol\n", s[i]);
            i++;
        }
    }
    return 0;
}
