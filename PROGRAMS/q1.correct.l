
%{
#include <stdio.h>
%}

letter [A-Za-z]
digit [0-9]
id {letter}({letter}|{digit})*
num {digit}+
floatnum {digit}+\.{digit}+

%%
if|else|while  {printf("%s - Keyword\n", yytext);}
{floatnum}     {printf("%s - Floating-point number\n", yytext);}
{id}           {printf("%s - Identifier\n", yytext);}
{num}          {printf("%s - Integer\n", yytext);}
[ \t\n]+       ;
.              {printf("%s - Invalid token\n", yytext);}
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
