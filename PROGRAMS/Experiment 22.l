%{
#include <stdio.h>
%}

%option noyywrap

%%
\<[^>\n]+\>    { printf("HTML Tag: %s\n", yytext); }
.|\n           { }
%%

int main()
{
    extern FILE *yyin;
    yyin = fopen("sample.html", "r");

    if (!yyin)
    {
        printf("Cannot open sample.html\n");
        return 1;
    }

    yylex();
    fclose(yyin);

    return 0;
}