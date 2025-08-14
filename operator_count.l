%{
#include <stdio.h>
#include <stdlib.h>
int operator_count = 0;
%}

%%

"=="   { printf("Found operator: ==\n"); operator_count++; }
"!="   { printf("Found operator: !=\n"); operator_count++; }
"<="   { printf("Found operator: <=\n"); operator_count++; }
">="   { printf("Found operator: >=\n"); operator_count++; }
"&&"   { printf("Found operator: &&\n"); operator_count++; }
"||"   { printf("Found operator: ||\n"); operator_count++; }
"++"   { printf("Found operator: ++\n"); operator_count++; }
"--"   { printf("Found operator: --\n"); operator_count++; }
"<<"   { printf("Found operator: <<\n"); operator_count++; }
">>"   { printf("Found operator: >>\n"); operator_count++; }
"+="   { printf("Found operator: +=\n"); operator_count++; }
"-="   { printf("Found operator: -=\n"); operator_count++; }
"*="   { printf("Found operator: *=\n"); operator_count++; }
"/="   { printf("Found operator: /=\n"); operator_count++; }
"%="   { printf("Found operator: %=\n"); operator_count++; }
"+"    { printf("Found operator: +\n"); operator_count++; }
"-"    { printf("Found operator: -\n"); operator_count++; }
"*"    { printf("Found operator: *\n"); operator_count++; }
"/"    { printf("Found operator: /\n"); operator_count++; }
"%"    { printf("Found operator: %\n"); operator_count++; }
"="    { printf("Found operator: =\n"); operator_count++; }
"<"    { printf("Found operator: <\n"); operator_count++; }
">"    { printf("Found operator: >\n"); operator_count++; }
"!"    { printf("Found operator: !\n"); operator_count++; }
"&"    { printf("Found operator: &\n"); operator_count++; }
"|"    { printf("Found operator: |\n"); operator_count++; }
"^"    { printf("Found operator: ^\n"); operator_count++; }
"~"    { printf("Found operator: ~\n"); operator_count++; }
"."    { printf("Found operator: .\n"); operator_count++; }

[ \t\n]   ;  // Ignore whitespace
.         { /* Ignore other characters */ }

%%

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        printf("Cannot open file %s\n", argv[1]);
        exit(1);
    }

    yylex();

    printf("Total operators found: %d\n", operator_count);

    fclose(yyin);
    return 0;
}

int yywrap() {
    return 1;
}