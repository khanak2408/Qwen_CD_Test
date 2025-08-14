%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
void yyerror(const char *s);
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%

input : exp '\n' {
    printf("Result: %d\n", $1);
    return 0;
}
;

exp
    : exp '+' exp      { $$ = $1 + $3; }
    | exp '-' exp      { $$ = $1 - $3; }
    | exp '*' exp      { $$ = $1 * $3; }
    | exp '/' exp      {
        if ($3 == 0) {
            yyerror("Division by zero");
            exit(1);
        }
        $$ = $1 / $3;
    }
    | '(' exp ')'      { $$ = $2; }
    | NUMBER           { $$ = $1; }
;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main() {
    printf("Enter an arithmetic expression:\n");
    printf("Supported operators: +, -, *, /, and parentheses\n");
    printf("Example: 3 + 4 * 2\n");

    yyparse();
    return 0;
}