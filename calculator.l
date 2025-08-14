%{
#include "calculator.tab.h"
%}

%%

[0-9]+      { yylval = atoi(yytext); return NUMBER; }
[+]         { return '+'; }
[-]         { return '-'; }
[*]         { return '*'; }
[/]         { return '/'; }
[(]         { return '('; }
[)]         { return ')'; }
[ \t]       ; // Ignore whitespace
\n          { return '\n'; }
.           { printf("Invalid character: %c\n", yytext[0]); exit(1); }

%%

int yywrap() {
    return 1;
}