%{
#include <stdio.h>
#include <stdlib.h>
%}

%%

[0-9]{10} {
    printf("Valid mobile number: %s\n", yytext);
}

https?://([a-zA-Z0-9.-]+\.[a-zA-Z]{2,4})(/[^\s]*)? {
    printf("Valid URL: %s\n", yytext);
}

[a-zA-Z_][a-zA-Z0-9_]* {
    printf("Valid identifier: %s\n", yytext);
}

(0[1-9]|[12][0-9]|3[01])/(0[1-9]|1[0-2])/[0-9]{4} {
    printf("Valid date: %s\n", yytext);
}

([01][0-9]|2[0-3]):[0-5][0-9]:[0-5][0-9] {
    printf("Valid time: %s\n", yytext);
}

[ \t\n]        ; // Ignore whitespace
.              ; // Ignore everything else

%%

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    yyin = file;
    yylex();

    fclose(file);
    return 0;
}

int yywrap() {
    return 1;
}