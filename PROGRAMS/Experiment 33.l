%{
#include <stdio.h>
%}

PROTOCOL    (http|https|ftp):\/\/
DOMAIN      (www\.)?[a-zA-Z0-9-]+(\.[a-zA-Z]{2,})+
PORT        (:[0-9]{1,5})?
PATH        (\/[a-zA-Z0-9_./?=&%-]*)?

%%
^{PROTOCOL}?{DOMAIN}{PORT}{PATH}$   { printf("Valid URL: %s\n", yytext); }
.+                                  { printf("Invalid URL: %s\n", yytext); }
\n                                  ;
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter URLs to validate (Press Ctrl+Z then Enter on Windows, or Ctrl+D on Linux to stop):\n");
    yylex();
    return 0;
}