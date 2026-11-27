%{
#include<stdio.h>
#include<string.h>
int max=0;
%}

%%
[a-zA-Z]+ {
    if(yyleng>max)
        max=yyleng;
}
[ \t\n]+ ;
. ;
%%

int main()
{
    printf("Enter sentence:\n");
    yylex();
    printf("Longest word length = %d\n",max);
    return 0;
}

int yywrap()
{
    return 1;
}