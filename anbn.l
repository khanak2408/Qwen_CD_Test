%{
#include "anbn.tab.h"
%}

%%
a    { return A; }
b    { return B; }
\n   { return 0; }
.    { printf("Invalid character: %c\n", yytext[0]); exit(1); }
%%

int yywrap() {
    return 1;
}