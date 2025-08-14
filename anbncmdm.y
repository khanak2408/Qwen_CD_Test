%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
void yyerror(const char *s);
%}

%token A B C D

%%

input : S '\n'        { printf("Valid string!\n"); return 0; }
    ;

S     : X Y
    ;

X     : A X B
    | A B
    ;

Y     : C Y D
    | C D
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Invalid string!\n");
    exit(1);
}

int main() {
    printf("Enter a string (consisting of 'a', 'b', 'c', 'd' only):\n");
    printf("The program recognizes strings of the form a^n b^n c^m d^m where n, m > 0\n");
    printf("Examples: abcd, aabbcd, abccdd, aabbccdd, etc.\n");
    
    yyparse();
    return 0;
}