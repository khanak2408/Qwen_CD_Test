%{
#include "anbncmdm.tab.h"
%}

%%

a           { return A; }
b           { return B; }
c           { return C; }
d           { return D; }
\n          { return '\n'; }
.           { printf("Invalid character: %c\n", yytext[0]); exit(1); }

%%

int yywrap() {
    return 1;
}