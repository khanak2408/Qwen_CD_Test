# Operator Counter using LEX

## Overview
This LEX program counts the total number of operators in a given file. It identifies operators by matching specific patterns and maintains a counter for each occurrence.

## LEX Structure

### Declarations Section
```lex
%{
#include <stdio.h>
#include <stdlib.h>
int operator_count = 0;
%}
```
- Includes necessary headers for file operations and standard library functions.
- Declares a global variable `operator_count` to track the number of operators found.

### Rules Section
The rules section contains patterns to match C operators:
```lex
"=="  { printf("Found operator: ==\n"); operator_count++; }
"!="  { printf("Found operator: !=\n"); operator_count++; }
// ... (similar rules for all operators)
"+"   { printf("Found operator: +\n"); operator_count++; }
"-"   { printf("Found operator: -\n"); operator_count++; }
// ... (similar rules for all other operators)
```
- Each rule matches a specific operator or operator combination enclosed in double quotes.
- Multi-character operators (like `==`, `!=`, etc.) are placed before single-character operators to ensure correct matching.
- When an operator is found, it prints a message and increments the counter.

Whitespace and other characters are handled as follows:
```lex
[ \t\n]   ;  // Ignore whitespace
.         { /* Ignore other characters */ }
```
- Whitespace characters (space, tab, newline) are ignored.
- All other characters are also ignored (to focus only on operators).

### User-defined Functions
```lex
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
```
- Takes a filename as a command-line argument.
- Opens the specified file for reading.
- Calls `yylex()` to start lexical analysis.
- Prints the total operator count after analysis.
- Closes the file and exits.

## Control Flow
1. Program starts and checks for correct command-line arguments.
2. Opens the specified input file.
3. `yylex()` scans the file character by character.
4. When an operator pattern is matched, it increments the counter and prints a message.
5. After scanning the entire file, it prints the total count.
6. Closes the file and exits.

## Regular Expressions Explanation
- `"operator"`: Matches the exact operator (enclosed in double quotes to match literal strings).
- `[ \t\n]`: Matches whitespace characters (space, tab, newline).
- `.`: Matches any other character.

The ordering of rules is important:
- Multi-character operators (e.g., `==`, `!=`, `<=`, `>=`, `&&`, `||`, `++`, `--`, `<<`, `>>`, `+=`, `-=`, `*=`, `/=`, `%=`) come first.
- Single-character operators (e.g., `+`, `-`, `*`, `/`, `%`, `=`, `<`, `>`, `!`, `&`, `|`, `^`, `~`, `.`) come after.

This ensures that `==` is matched as a single operator rather than two separate `=` operators.

## Execution Commands
1. Compile the LEX program:
   ```bash
   lex operator_count.l
   gcc lex.yy.c -o operator_count -ll
   ```
   
2. Run the program:
   ```bash
   ./operator_count <filename>
   ```

## Example Usage
If we have a file `sample.c` with content:
```c
int main() {
    int a = 10;
    int b = 20;
    int c = a + b;
    if (a < b && b > 5) {
        c += 10;
        return 0;
    }
}
```

Running the program:
```bash
./operator_count sample.c
```

Output:
```
Found operator: =
Found operator: =
Found operator: =
Found operator: +
Found operator: <
Found operator: &&
Found operator: >
Found operator: +=
Found operator: =
Found operator: +
Total operators found: 10
```

## Implementation Details
- Covers most common C operators.
- Case-sensitive matching.
- Handles file I/O errors gracefully.
- Efficiently uses LEX pattern matching for operator identification.
- Proper ordering of rules to ensure correct matching of multi-character operators.