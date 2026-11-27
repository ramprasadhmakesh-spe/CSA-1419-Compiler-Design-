
%{
#include <stdio.h>
%}

letter [A-Za-z]
digit [0-9]
id {letter}+
number {digit}+

%%
int|float|if    {printf("Keyword");}
{id}            {printf("Identifier");}
{number}        {printf("Number");}
[+*/=-]         {printf("Operator");}
[(){};]         {printf("Separator");}
.               {printf("Error");}
%%
