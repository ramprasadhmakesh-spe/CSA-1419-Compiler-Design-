%{
#include <stdio.h>
int characters = 0, words = 0, lines = 0;
%}

%option noyywrap

%%
"//".*              { }
"/*"([^*]|\*+[^*/])*\*+"/" { }
\n                  { lines++; }
[ \t\r]+            { }
[A-Za-z0-9_]+       { words++; characters += yyleng; }
.                   { characters += yyleng; }
%%

int main()
{
    extern FILE *yyin;

    yyin = fopen("sample.c", "r");

    if (yyin == NULL)
    {
        printf("Cannot open sample.c\n");
        return 1;
    }

    yylex();

    printf("\nNumber of lines: %d\n", lines);
    printf("Number of words: %d\n", words);
    printf("Number of characters: %d\n", characters);

    fclose(yyin);
    return 0;
}