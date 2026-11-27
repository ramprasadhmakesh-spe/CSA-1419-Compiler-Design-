%{
#include<stdio.h>
#include<string.h>
char old[50],new[50];
%}

%%
[a-zA-Z]+ {
    if(strcmp(yytext,old)==0)
        printf("%s",new);
    else
        printf("%s",yytext);
}
. {ECHO;}
%%

int main()
{
    printf("Enter old word:\n");
    scanf("%s",old);

    printf("Enter new word:\n");
    scanf("%s",new);

    yyin=fopen("input.txt","r");

    if(yyin==NULL)
    {
        printf("File not found");
        return 1;
    }

    yylex();
    fclose(yyin);
    return 0;
}

int yywrap()
{
    return 1;
}