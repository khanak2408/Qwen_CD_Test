#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 100
#define NAME_LENGTH 50

// Structure to represent a symbol table entry
struct Symbol {
    char name[NAME_LENGTH];
    char type[20];
    int size;
    int address;
};

// Symbol table
struct Symbol symbolTable[MAX_SYMBOLS];
int symbolCount = 0;

// Function to insert a symbol into the symbol table
void insertSymbol() {
    if (symbolCount >= MAX_SYMBOLS) {
        printf("Symbol table is full!\n");
        return;
    }
    
    struct Symbol newSymbol;
    
    printf("Enter symbol name: ");
    scanf("%s", newSymbol.name);
    
    // Check if symbol already exists
    for (int i = 0; i < symbolCount; i++) {
        if (strcmp(symbolTable[i].name, newSymbol.name) == 0) {
            printf("Symbol '%s' already exists!\n", newSymbol.name);
            return;
        }
    }
    
    printf("Enter symbol type: ");
    scanf("%s", newSymbol.type);
    
    printf("Enter symbol size: ");
    scanf("%d", &newSymbol.size);
    
    // Assign address (simple allocation)
    if (symbolCount == 0) {
        newSymbol.address = 1000; // Starting address
    } else {
        newSymbol.address = symbolTable[symbolCount - 1].address + symbolTable[symbolCount - 1].size;
    }
    
    symbolTable[symbolCount] = newSymbol;
    symbolCount++;
    
    printf("Symbol inserted successfully at address %d\n", newSymbol.address);
}

// Function to delete a symbol from the symbol table
void deleteSymbol() {
    if (symbolCount == 0) {
        printf("Symbol table is empty!\n");
        return;
    }
    
    char name[NAME_LENGTH];
    printf("Enter symbol name to delete: ");
    scanf("%s", name);
    
    int found = -1;
    // Find the symbol
    for (int i = 0; i < symbolCount; i++) {
        if (strcmp(symbolTable[i].name, name) == 0) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Symbol '%s' not found!\n", name);
        return;
    }
    
    // Shift elements to fill the gap
    for (int i = found; i < symbolCount - 1; i++) {
        symbolTable[i] = symbolTable[i + 1];
    }
    
    symbolCount--;
    printf("Symbol '%s' deleted successfully!\n", name);
    
    // Update addresses of remaining symbols
    if (found < symbolCount) {
        for (int i = found; i < symbolCount; i++) {
            if (i == 0) {
                symbolTable[i].address = 1000;
            } else {
                symbolTable[i].address = symbolTable[i - 1].address + symbolTable[i - 1].size;
            }
        }
    }
}

// Function to display all symbols in the symbol table
void displaySymbols() {
    if (symbolCount == 0) {
        printf("Symbol table is empty!\n");
        return;
    }
    
    printf("\nSymbol Table:\n");
    printf("--------------------------------------------------\n");
    printf("%-15s %-10s %-10s %-10s\n", "Name", "Type", "Size", "Address");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < symbolCount; i++) {
        printf("%-15s %-10s %-10d %-10d\n", 
               symbolTable[i].name, 
               symbolTable[i].type, 
               symbolTable[i].size, 
               symbolTable[i].address);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    int choice;
    
    while (1) {
        printf("\nSymbol Table Operations:\n");
        printf("1. Insert Symbol\n");
        printf("2. Delete Symbol\n");
        printf("3. Display Symbols\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                insertSymbol();
                break;
            case 2:
                deleteSymbol();
                break;
            case 3:
                displaySymbols();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}