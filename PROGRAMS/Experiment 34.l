%{
#include <stdio.h>
%}

SEP     [-/]
YEAR    (19[0-9]{2}|20[0-9]{2})
D28     (0[1-9]|1[0-9]|2[0-8]){SEP}(0[1-9]|1[0-2]){SEP}{YEAR}
D30     (29|30){SEP}(0[13-9]|1[0-2]){SEP}{YEAR}
D31     31{SEP}(0[13578]|1[02]){SEP}{YEAR}

%%
^({D28}|{D30}|{D31})$   { printf("Valid DOB: %s\n", yytext); }
.+                      { printf("Invalid DOB: %s\n", yytext); }
\n                      ;
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter Student DOBs in DD/MM/YYYY or DD-MM-YYYY format (Ctrl+Z then Enter on Windows, or Ctrl+D on Linux to stop):\n");
    yylex();
    return 0;
}