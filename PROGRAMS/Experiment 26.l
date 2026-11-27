%{
#include <stdio.h>
int valid = 0;
%}

%%
^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$   { valid = 1; }
\n                                                  { return 0; }
.                                                   { /* Consume other characters */ }
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter an email address: ");
    yylex();
    if (valid)
        printf("Valid Email Address\n");
    else
        printf("Invalid Email Address\n");
    return 0;
}