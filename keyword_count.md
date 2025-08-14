# Keyword Counter using LEX

## Overview
This LEX program counts the total number of C keywords in a given file. It identifies keywords by matching specific patterns and maintains a counter for each occurrence.

## LEX Structure

### Declarations Section
```lex
%{
#include <stdio.h>
#include <stdlib.h>
int keyword_count = 0;
%}
```
- Includes necessary headers for file operations and standard library functions.
- Declares a global variable `keyword_count` to track the number of keywords found.

### Rules Section
The rules section contains patterns to match C keywords:
```lex
"auto"      { printf("Found keyword: auto\n"); keyword_count++; }
"break"     { printf("Found keyword: break\n"); keyword_count++; }
// ... (similar rules for all C keywords)
```
- Each rule matches a specific keyword enclosed in double quotes.
- When a keyword is found, it prints a message and increments the counter.

Whitespace and other characters are handled as follows:
```lex
[ \t\n]     ; // Ignore whitespace
.           { /* Ignore other characters */ }
```
- Whitespace characters (space, tab, newline) are ignored.
- All other characters are also ignored (to focus only on keywords).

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
    
    printf("Total keywords found: %d\n", keyword_count);
    
    fclose(yyin);
    return 0;
}
```
- Takes a filename as a command-line argument.
- Opens the specified file for reading.
- Calls `yylex()` to start lexical analysis.
- Prints the total keyword count after analysis.
- Closes the file and exits.

## Control Flow
1. Program starts and checks for correct command-line arguments.
2. Opens the specified input file.
3. `yylex()` scans the file character by character.
4. When a keyword pattern is matched, it increments the counter and prints a message.
5. After scanning the entire file, it prints the total count.
6. Closes the file and exits.

## Regular Expressions Explanation
- `"keyword"`: Matches the exact keyword (enclosed in double quotes to match literal strings).
- `[ \t\n]`: Matches whitespace characters (space, tab, newline).
- `.`: Matches any other character.

## Execution Commands
1. Compile the LEX program:
   ```bash
   lex keyword_count.l
   yacc -d keyword_count.y  # If there's a YACC file (not needed for this program)
   gcc lex.yy.c -o keyword_count -ll
   ```
   
2. Run the program:
   ```bash
   ./keyword_count <filename>
   ```

## Example Usage
If we have a file `sample.c` with content:
```c
int main() {
    int a = 10;
    if (a > 5) {
        return 0;
    }
}
```

Running the program:
```bash
./keyword_count sample.c
```

Output:
```
Found keyword: int
Found keyword: int
Found keyword: if
Found keyword: return
Total keywords found: 4
```

## Implementation Details
- Only counts C keywords (not C++ keywords).
- Case-sensitive matching.
- Handles file I/O errors gracefully.
- Efficiently uses LEX pattern matching for keyword identification.