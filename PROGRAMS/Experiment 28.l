%{
#include <stdio.h>
int valid = 0;
%}

%%
^(\+91|0)?[6-9][0-9]{9}$    { valid = 1; }
\n                          { return 0; }
.                           { /* Consume other characters */ }
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter employee mobile number: ");
    yylex();
    if (valid)
        printf("Valid Mobile Number\n");
    else
        printf("Invalid Mobile Number\n");
    return 0;
}