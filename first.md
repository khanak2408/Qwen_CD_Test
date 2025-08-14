# FIRST Set Calculator

## Overview
This C program calculates the FIRST sets for non-terminals in a given context-free grammar. The FIRST set of a non-terminal is the set of terminals that can appear as the first symbol in strings derived from that non-terminal.

## Program Logic

### Data Structures
- `productions[MAX][MAX]`: 2D array to store grammar productions
- `firstSets[MAX][MAX]`: 2D array to store FIRST sets for each non-terminal
- `firstCount[MAX]`: Array to store the count of elements in each FIRST set
- `numProductions`: Integer to store the number of grammar productions

### Key Functions

#### isNonTerminal(char c)
Checks if a character is an uppercase letter (A-Z), which represents a non-terminal in this implementation.

#### isTerminal(char c)
Checks if a character is a terminal symbol (lowercase letters, operators, etc.).

#### hasEpsilon(char nonTerminal)
Checks if epsilon (#) is present in the FIRST set of a non-terminal.

#### addToFirstSet(char nonTerminal, char terminal)
Adds a terminal to the FIRST set of a non-terminal if it's not already present.

#### computeFirst(char symbol)
Computes the FIRST set for a given symbol (terminal or non-terminal):
- For terminals, returns immediately (FIRST of a terminal is the terminal itself)
- For non-terminals, processes all productions of that non-terminal
- Adds terminals directly to FIRST set
- For non-terminal symbols on the right-hand side, recursively computes their FIRST sets

### Algorithm
1. Read the number of productions
2. Read all productions in the format "E->E+T"
3. Initialize FIRST sets for all non-terminals
4. For each non-terminal, compute its FIRST set:
   - Process all productions of the non-terminal
   - For each production, examine the first symbol on the right-hand side
   - If it's a terminal, add it to the FIRST set
   - If it's a non-terminal, add all terminals from its FIRST set (except epsilon)
   - Handle epsilon transitions appropriately
5. Display the computed FIRST sets

### Control Flow
```
Main → Get number of productions → 
Read productions → Initialize FIRST sets → 
Compute FIRST sets → Display results
```

## Code Explanation

### Grammar Representation
Productions are stored as strings in the format "E->E+T" where:
- First character is the left-hand side non-terminal
- Characters after "->" form the right-hand side

### FIRST Set Computation
The algorithm handles:
- Direct terminals in productions
- Non-terminals by recursively computing their FIRST sets
- Epsilon productions (#)
- Simple sequences (does not fully handle complex cases with multiple symbols)

### Limitations
This is a simplified implementation that:
- Only considers the first symbol of each production
- Does not fully implement the standard algorithm for sequences of symbols
- Would need enhancement for complete FIRST set computation

## Execution Commands

Compile:
```bash
gcc first.c -o first
```

Run:
```bash
./first
# Then enter number of productions and productions when prompted
```

## Sample Input
```
Enter the number of productions: 4
Enter the productions (format: E->E+T):
E->TA
A->+TA
A->#
T->i
```

## Sample Output
```
FIRST sets:
FIRST(E) = { i }
FIRST(A) = { +, epsilon }
FIRST(T) = { i }
```

## Time Complexity
- Depends on the number of productions and symbols
- Simplified implementation: O(n*m) where n is the number of productions and m is the average length of right-hand sides

## Space Complexity
- O(N*M) where N is the maximum number of non-terminals and M is the maximum size of FIRST sets

## Possible Improvements
1. Implement the complete algorithm for sequences of symbols
2. Handle left recursion properly
3. Add support for more complex grammars
4. Improve error checking for invalid input
5. Add support for displaying FOLLOW sets as well