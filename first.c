#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// Grammar structure
char productions[MAX][MAX];
int numProductions;

// FIRST sets
char firstSets[MAX][MAX];
int firstCount[MAX];

// Function to check if a character is a non-terminal
int isNonTerminal(char c) {
    return (c >= 'A' && c <= 'Z');
}

// Function to check if a character is a terminal
int isTerminal(char c) {
    return ((c >= 'a' && c <= 'z') || c == '+' || c == '*' || c == '(' || c == ')' || c == '#' || c == 'i');
}

// Function to check if epsilon is in FIRST set of a non-terminal
int hasEpsilon(char nonTerminal) {
    int index = nonTerminal - 'A';
    for (int i = 0; i < firstCount[index]; i++) {
        if (firstSets[index][i] == '#') {
            return 1;
        }
    }
    return 0;
}

// Function to add a terminal to FIRST set if not already present
void addToFirstSet(char nonTerminal, char terminal) {
    int index = nonTerminal - 'A';
    for (int i = 0; i < firstCount[index]; i++) {
        if (firstSets[index][i] == terminal) {
            return; // Already present
        }
    }
    firstSets[index][firstCount[index]++] = terminal;
}

// Function to compute FIRST set for a symbol
void computeFirst(char symbol) {
    if (isTerminal(symbol)) {
        return; // FIRST of a terminal is the terminal itself
    }
    
    int index = symbol - 'A';
    // If FIRST set is already computed, return
    if (firstCount[index] > 0) {
        return;
    }
    
    // Process all productions of this non-terminal
    for (int i = 0; i < numProductions; i++) {
        if (productions[i][0] == symbol) {
            // Process right-hand side of production
            int j = 3; // Start after "A -> "
            char firstSymbol = productions[i][j];
            
            if (isTerminal(firstSymbol)) {
                // If first symbol is terminal, add to FIRST set
                addToFirstSet(symbol, firstSymbol);
            } else if (isNonTerminal(firstSymbol)) {
                // If first symbol is non-terminal, compute its FIRST set
                computeFirst(firstSymbol);
                int firstIndex = firstSymbol - 'A';
                
                // Add all terminals from FIRST of firstSymbol (except epsilon)
                for (int k = 0; k < firstCount[firstIndex]; k++) {
                    if (firstSets[firstIndex][k] != '#') {
                        addToFirstSet(symbol, firstSets[firstIndex][k]);
                    }
                }
                
                // If epsilon is in FIRST of firstSymbol, continue with next symbol
                // For simplicity, we're handling only the first symbol in this implementation
                // A complete implementation would handle the entire right-hand side
                if (hasEpsilon(firstSymbol)) {
                    // This is a simplified version - a complete implementation would be more complex
                    // For now, we'll just add epsilon if the production is just epsilon
                    if (productions[i][3] == '#' && productions[i][4] == '\0') {
                        addToFirstSet(symbol, '#');
                    }
                }
            } else if (firstSymbol == '#') {
                // If production is epsilon, add epsilon to FIRST set
                addToFirstSet(symbol, '#');
            }
        }
    }
}

int main() {
    printf("Enter the number of productions: ");
    scanf("%d", &numProductions);
    
    printf("Enter the productions (format: E->E+T):\n");
    for (int i = 0; i < numProductions; i++) {
        scanf("%s", productions[i]);
    }
    
    // Initialize FIRST sets
    for (int i = 0; i < MAX; i++) {
        firstCount[i] = 0;
    }
    
    // Compute FIRST sets for all non-terminals
    for (int i = 0; i < numProductions; i++) {
        char nonTerminal = productions[i][0];
        computeFirst(nonTerminal);
    }
    
    // Display FIRST sets
    printf("\nFIRST sets:\n");
    for (int i = 0; i < numProductions; i++) {
        char nonTerminal = productions[i][0];
        int index = nonTerminal - 'A';
        
        // Only display if we have computed something for this non-terminal
        int found = 0;
        for (int k = 0; k < i; k++) {
            if (productions[k][0] == nonTerminal) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("FIRST(%c) = { ", nonTerminal);
            for (int j = 0; j < firstCount[index]; j++) {
                if (firstSets[index][j] == '#') {
                    printf("epsilon");
                } else {
                    printf("%c", firstSets[index][j]);
                }
                if (j < firstCount[index] - 1) {
                    printf(", ");
                }
            }
            printf(" }\n");
        }
    }
    
    return 0;
}