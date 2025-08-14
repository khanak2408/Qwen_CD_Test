%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
void yyerror(const char *s);
%}

%token A B

%%

S : A S B
    | /* empty */
    ;

%%

void yyerror(const char *s) {
        fprintf(stderr, "Error: %s\n", s);
}

int main() {
        printf("Enter a string (consisting of 'a' and 'b' only):\n");
        printf("The program recognizes strings of the form a^n b^n where n >= 0\n");
        printf("Examples: (empty string), ab, aabb, aaabbb, etc.\n");

        yyparse();

        printf("Valid string!\n");
        return 0;
}