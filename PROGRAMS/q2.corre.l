
%{
#include <stdio.h>
%}

%%
"<="    {printf("%s - Less than or equal operator\n", yytext);}
">="    {printf("%s - Greater than or equal operator\n", yytext);}
"=="    {printf("%s - Equality operator\n", yytext);}
"<"     {printf("%s - Less than operator\n", yytext);}
">"     {printf("%s - Greater than operator\n", yytext);}
"="     {printf("%s - Assignment operator\n", yytext);}
[a-zA-Z][a-zA-Z0-9]* {printf("%s - Identifier\n", yytext);}
[ \t\n]+ ;
.       {printf("%s - Other character\n", yytext);}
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
