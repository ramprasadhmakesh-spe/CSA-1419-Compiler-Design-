
%{
#include <stdio.h>
%}

letter [A-Za-z]
digit [0-9]
id {letter}({letter}|{digit})*
number {digit}+
floatnum {digit}+\.{digit}+

%%
int|float|if       {printf("%s - Keyword\n", yytext);}
{floatnum}         {printf("%s - Floating-point number\n", yytext);}
{id}               {printf("%s - Identifier\n", yytext);}
{number}           {printf("%s - Integer constant\n", yytext);}
[+\-*/=<>]         {printf("%s - Operator\n", yytext);}
[(){};,]           {printf("%s - Separator\n", yytext);}
[ \t\n]+           ;
.                  {printf("%s - Invalid token\n", yytext);}
%%

int main()
{
    printf("Enter the source code:\n");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}
