
%{
#include<stdio.h>
%}

letter [A-Z a-z]
digit [0-9]
id {letter}({letter}|{digit})*
num {digit}+
float {digit}+.{digit}+

%%
if|else|while {printf("Keyword");}
{id}           {printf("Identifier");}
{num}          {printf("Number");}
{float}        {printf("Float");}
[ \t\n]        ;
.              {printf("Invalid");}
%%
