# Symbol Table Implementation

## Overview
This C program implements a symbol table data structure with basic operations: insert, delete, and display. A symbol table is a data structure used by compilers to store information about identifiers (variables, functions, etc.) encountered during compilation.

## Program Structure

### Data Structure
- `struct Symbol`: Represents an entry in the symbol table with:
  - `name`: Identifier name (up to 49 characters)
  - `type`: Data type of the identifier
  - `size`: Memory size required
  - `address`: Memory address assigned to the identifier
- `symbolTable[]`: Array of Symbol structures (max 100 entries)
- `symbolCount`: Current number of entries in the table

### Memory Allocation Strategy
- First symbol is assigned address 1000
- Subsequent symbols are assigned addresses sequentially based on the previous symbol's address and size
- When a symbol is deleted, addresses of remaining symbols are recalculated

## Operations

### 1. Insert Symbol
1. Check if table is full
2. Get symbol details from user (name, type, size)
3. Check for duplicate names
4. Assign memory address
5. Add entry to the table

### 2. Delete Symbol
1. Check if table is empty
2. Get symbol name to delete
3. Search for the symbol
4. Remove entry and shift remaining entries
5. Recalculate addresses for remaining symbols

### 3. Display Symbols
1. Check if table is empty
2. Print formatted table with headers
3. Display all entries with their details

## Control Flow
```
Main → Display menu → Get user choice → 
Execute selected operation → Return to menu
```

Each operation function handles its specific task and returns to the main menu loop.

## Code Explanation

### Symbol Structure
```c
struct Symbol {
    char name[NAME_LENGTH];
    char type[20];
    int size;
    int address;
};
```
This structure holds all necessary information about a symbol in the table.

### Address Assignment
```c
if (symbolCount == 0) {
    newSymbol.address = 1000;
} else {
    newSymbol.address = symbolTable[symbolCount - 1].address + symbolTable[symbolCount - 1].size;
}
```
This algorithm assigns addresses sequentially, ensuring no memory overlap.

### Deletion with Address Recalculation
When a symbol is deleted, all subsequent symbols have their addresses recalculated to maintain sequential allocation.

## Execution Commands

Compile:
```bash
gcc symbol_table.c -o symbol_table
```

Run:
```bash
./symbol_table
```

## Sample Session
```
Symbol Table Operations:
1. Insert Symbol
2. Delete Symbol
3. Display Symbols
4. Exit
Enter your choice: 1
Enter symbol name: count
Enter symbol type: int
Enter symbol size: 4
Symbol inserted successfully at address 1000

Symbol Table Operations:
1. Insert Symbol
2. Delete Symbol
3. Display Symbols
4. Exit
Enter your choice: 1
Enter symbol name: name
Enter symbol type: char
Enter symbol size: 20
Symbol inserted successfully at address 1004

Symbol Table Operations:
1. Insert Symbol
2. Delete Symbol
3. Display Symbols
4. Exit
Enter your choice: 3

Symbol Table:
--------------------------------------------------
Name            Type       Size       Address   
--------------------------------------------------
count           int        4          1000      
name            char       20         1004      
--------------------------------------------------

Symbol Table Operations:
1. Insert Symbol
2. Delete Symbol
3. Display Symbols
4. Exit
Enter your choice: 2
Enter symbol name to delete: count
Symbol 'count' deleted successfully!

Symbol Table Operations:
1. Insert Symbol
2. Delete Symbol
3. Display Symbols
4. Exit
Enter your choice: 3

Symbol Table:
--------------------------------------------------
Name            Type       Size       Address   
--------------------------------------------------
name            char       20         1000      
--------------------------------------------------
```

## Time Complexity
- Insert: O(n) - Need to check for duplicates
- Delete: O(n) - Need to search and shift elements
- Display: O(n) - Need to print all elements

## Space Complexity
- O(MAX_SYMBOLS * sizeof(Symbol)) - Fixed size array

## Possible Improvements
1. Dynamic memory allocation instead of fixed array
2. Hash table implementation for faster lookups
3. Support for scopes and nested symbols
4. Persistent storage to file
5. Additional attributes (line number, scope level, etc.)