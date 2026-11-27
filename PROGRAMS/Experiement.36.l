%{
#include<stdio.h>
#include<stdlib.h>
%}

%%
[0-9]+ {printf("Number: %s\n",yytext);}
"+" {printf("Addition\n");}
"-" {printf("Subtraction\n");}
"*" {printf("Multiplication\n");}
"/" {printf("Division\n");}
[ \t\n]+ ;
. ;
%%

int main()
{
    printf("Enter expression:\n");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}