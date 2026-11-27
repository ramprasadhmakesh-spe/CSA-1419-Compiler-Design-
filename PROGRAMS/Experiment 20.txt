%{
#include <stdio.h>
int macros = 0, headers = 0;
%}

%option noyywrap

%%
^[ \t]*"#define"[ \t]+[^ \t\n]+ {
    macros++;
}

^[ \t]*"#include"[ \t]*"<"[^>\n]+">" {
    headers++;
    printf("Header File: %s\n", yytext);
}

[0-9]+(\.[0-9]+)? {
    printf("Constant: %s\n", yytext);
}

\"([^\\\"]|\\.)*\" {
    printf("String Constant: %s\n", yytext);
}

\'([^\\\']|\\.)*\' {
    printf("Character Constant: %s\n", yytext);
}

.|\n { }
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

    printf("\nNumber of Macros: %d\n", macros);
    printf("Number of Header Files: %d\n", headers);

    fclose(yyin);
    return 0;
}