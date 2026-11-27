%{
#include <stdio.h>
%}

%%
#.*                                 { printf("%s\t -> Preprocessor Directive\n", yytext); }
int|void|float|char|return|if|else  { printf("%s\t -> Keyword\n", yytext); }
\"[^\"]*\"                          { printf("%s\t -> String Literal\n", yytext); }
[a-zA-Z_][a-zA-Z0-9_]*              { printf("%s\t -> Identifier\n", yytext); }
[0-9]+                              { printf("%s\t -> Constant / Number\n", yytext); }
[=+\-*/]                            { printf("%s\t -> Operator\n", yytext); }
[;,(){}]                            { printf("%s\t -> Special Symbol / Delimiter\n", yytext); }
[ \t\n]+                            { /* Ignore whitespace */ }
.                                   { printf("%s\t -> Unknown Token\n", yytext); }
%%

int yywrap() {
    return 1;
}

int main() {
    FILE *fp = fopen("sample.c", "r");
    if (!fp) {
        printf("Error: Cannot open sample.c\n");
        return 1;
    }
    yyin = fp;
    yylex();
    fclose(fp);
    return 0;
}