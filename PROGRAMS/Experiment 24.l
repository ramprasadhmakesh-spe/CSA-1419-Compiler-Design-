%{
#include <stdio.h>
int comment_lines = 0;
FILE *out;
%}

%option noyywrap

%x COMMENT

%%
"//"[^\n]* {
    comment_lines++;
    fputc(' ', out);
}

"/*" {
    comment_lines++;
    fputc(' ', out);
    BEGIN(COMMENT);
}

<COMMENT>"*/" {
    BEGIN(INITIAL);
}

<COMMENT>\n {
    comment_lines++;
    fputc('\n', out);
}

<COMMENT>. {
}

\n {
    fputc('\n', out);
}

. {
    fputc(yytext[0], out);
}
%%

int main()
{
    extern FILE *yyin;

    yyin = fopen("input.c", "r");
    if (!yyin)
    {
        printf("Cannot open input.c\n");
        return 1;
    }

    out = fopen("output.c", "w");
    if (!out)
    {
        printf("Cannot create output.c\n");
        fclose(yyin);
        return 1;
    }

    yylex();

    printf("Number of comment lines: %d\n", comment_lines);
    printf("Comments removed successfully.\n");
    printf("Output saved in output.c\n");

    fclose(yyin);
    fclose(out);

    return 0;
}