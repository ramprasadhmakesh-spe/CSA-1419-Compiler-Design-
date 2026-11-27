
%{
#include<stdio.h>
%}
%%
"int"|"float"|"char"|"double"|"if"|"else"|"while"|"for"|"return"|"void"|"break"|"continue"|"switch"|"case"|"default"|"long"|"short"|"unsigned"|"signed"|"const"|"static"|"struct"|"union"|"enum"|"typedef"|"extern"|"register"|"goto"|"sizeof"|"auto"|"volatile"    { printf("%s - Keyword\n", yytext); }
[a-zA-Z_][a-zA-Z0-9_]*    { printf("%s - Identifier\n", yytext); }
[0-9]+    { printf("%s - Number\n", yytext); }
[ \t\n]+    ;
.    ;
%%
int main()
{
    printf("Enter the input:\n");
    yylex();
    return 0;
}
int yywrap()
{
    return 1;
}
