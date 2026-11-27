%{
#include<stdio.h>
#include<string.h>
int count=0;
char word[50];
%}

%%
[a-zA-Z]+ {
    if(strcmp(yytext,word)==0)
        count++;
}
[ \t\n]+ ;
. ;
%%

int main()
{
    printf("Enter word:\n");
    scanf("%s",word);
    getchar();

    printf("Enter sentence:\n");
    yylex();

    printf("Frequency = %d\n",count);
    return 0;
}

int yywrap()
{
    return 1;
}