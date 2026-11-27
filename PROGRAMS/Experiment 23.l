%{
#include <stdio.h>
int line = 1;
%}

%option noyywrap

%%
.*\n    {
    printf("%d\t%s", line, yytext);
    line++;
}
.+      {
    printf("%d\t%s\n", line, yytext);
    line++;
}
%%

int main()
{
    extern FILE *yyin;
    yyin = fopen("sample.c", "r");

    if (!yyin)
    {
        printf("Cannot open sample.c\n");
        return 1;
    }

    yylex();
    fclose(yyin);

    return 0;
}