%{
#include <stdio.h>
#include <stdlib.h>
int keyword_count = 0;
%}

%%

"auto"      { printf("Found keyword: auto\n"); keyword_count++; }
"break"     { printf("Found keyword: break\n"); keyword_count++; }
"case"      { printf("Found keyword: case\n"); keyword_count++; }
"char"      { printf("Found keyword: char\n"); keyword_count++; }
"const"     { printf("Found keyword: const\n"); keyword_count++; }
"continue"  { printf("Found keyword: continue\n"); keyword_count++; }
"default"   { printf("Found keyword: default\n"); keyword_count++; }
"do"        { printf("Found keyword: do\n"); keyword_count++; }
"double"    { printf("Found keyword: double\n"); keyword_count++; }
"else"      { printf("Found keyword: else\n"); keyword_count++; }
"enum"      { printf("Found keyword: enum\n"); keyword_count++; }
"extern"    { printf("Found keyword: extern\n"); keyword_count++; }
"float"     { printf("Found keyword: float\n"); keyword_count++; }
"for"       { printf("Found keyword: for\n"); keyword_count++; }
"goto"      { printf("Found keyword: goto\n"); keyword_count++; }
"if"        { printf("Found keyword: if\n"); keyword_count++; }
"int"       { printf("Found keyword: int\n"); keyword_count++; }
"long"      { printf("Found keyword: long\n"); keyword_count++; }
"register"  { printf("Found keyword: register\n"); keyword_count++; }
"return"    { printf("Found keyword: return\n"); keyword_count++; }
"short"     { printf("Found keyword: short\n"); keyword_count++; }
"signed"    { printf("Found keyword: signed\n"); keyword_count++; }
"sizeof"    { printf("Found keyword: sizeof\n"); keyword_count++; }
"static"    { printf("Found keyword: static\n"); keyword_count++; }
"struct"    { printf("Found keyword: struct\n"); keyword_count++; }
"switch"    { printf("Found keyword: switch\n"); keyword_count++; }
"typedef"   { printf("Found keyword: typedef\n"); keyword_count++; }
"union"     { printf("Found keyword: union\n"); keyword_count++; }
"unsigned"  { printf("Found keyword: unsigned\n"); keyword_count++; }
"void"      { printf("Found keyword: void\n"); keyword_count++; }
"volatile"  { printf("Found keyword: volatile\n"); keyword_count++; }
"while"     { printf("Found keyword: while\n"); keyword_count++; }

[ \t\n]     ; // Ignore whitespace
.           { /* Ignore other characters */ }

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

    printf("Total keywords found: %d\n", keyword_count);

    fclose(yyin);
    return 0;
}

int yywrap() {
    return 1;
}