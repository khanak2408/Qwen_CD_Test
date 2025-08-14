#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is an operator
int isOperator(char ch) {
    char operators[] = "+-*/%=<>!&|^~.";
    int len = strlen(operators);
    
    for (int i = 0; i < len; i++) {
        if (ch == operators[i]) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a two-character string is a compound operator
int isCompoundOperator(char* str) {
    char* compoundOps[] = {"==", "!=", "<=", ">=", "&&", "||", "++", "--", "<<", ">>", "+=", "-=", "*=", "/=", "%="};
    int len = sizeof(compoundOps) / sizeof(compoundOps[0]);
    
    for (int i = 0; i < len; i++) {
        if (strcmp(str, compoundOps[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char filename[100];
    FILE *file;
    char ch, prevCh = '\0';
    int operatorCount = 0;
    char buffer[3] = {0}; // Buffer to hold up to 2 characters
    
    printf("Enter the filename: ");
    scanf("%s", filename);
    
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    
    while ((ch = fgetc(file)) != EOF) {
        // Check for compound operators first
        if (prevCh != '\0') {
            buffer[0] = prevCh;
            buffer[1] = ch;
            buffer[2] = '\0';
            
            if (isCompoundOperator(buffer)) {
                printf("Found operator: %s\n", buffer);
                operatorCount++;
                prevCh = '\0'; // Reset prevCh to avoid double counting
                continue;
            } else {
                // Check if prevCh was a single character operator
                if (isOperator(prevCh)) {
                    printf("Found operator: %c\n", prevCh);
                    operatorCount++;
                }
            }
        }
        
        // Handle single character operators, but skip if part of a compound operator
        if (isOperator(ch)) {
            // Check if it could be the start of a compound operator
            char nextCh = fgetc(file);
            if (nextCh != EOF) {
                char temp[3] = {ch, nextCh, '\0'};
                if (isCompoundOperator(temp)) {
                    printf("Found operator: %s\n", temp);
                    operatorCount++;
                    prevCh = '\0'; // Reset to avoid double counting
                } else {
                    // It's a single operator
                    printf("Found operator: %c\n", ch);
                    operatorCount++;
                    prevCh = nextCh; // Save nextCh for next iteration
                }
            } else {
                // Last character in file
                printf("Found operator: %c\n", ch);
                operatorCount++;
                break;
            }
        } else {
            prevCh = ch;
        }
    }
    
    // Check if the last character was a single operator
    if (prevCh != '\0' && isOperator(prevCh)) {
        printf("Found operator: %c\n", prevCh);
        operatorCount++;
    }
    
    fclose(file);
    
    printf("Total number of operators in the file: %d\n", operatorCount);
    
    return 0;
}