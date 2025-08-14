# C Operator Counter

## Overview
This C program counts the total number of operators in a given file. It reads the file character by character, identifies both single-character and multi-character operators, and maintains a count of all operators found.

## Program Logic

### Data Structures
- `FILE *file`: File pointer for reading the input file
- `char filename[100]`: Buffer to store the filename
- `char ch, prevCh`: Variables to store current and previous characters
- `int operatorCount`: Counter for total operators found
- `char buffer[3]`: Buffer to hold up to 2 characters for checking compound operators

### Key Functions

#### isOperator(char ch)
Checks if a character is a single-character operator:
- Contains a string of all single-character operators
- Iterates through the string to find a match
- Returns 1 if the character is an operator, 0 otherwise

#### isCompoundOperator(char* str)
Checks if a two-character string is a compound operator:
- Contains an array of all compound operators
- Uses `strcmp()` to compare the input string with each compound operator
- Returns 1 if the string matches a compound operator, 0 otherwise

### Algorithm
1. Prompt user for filename
2. Open the file for reading
3. Initialize operator counter to zero
4. Read the file character by character using `fgetc()`
5. For each character:
   - Check if the previous character and current character form a compound operator
   - If so, increment the counter and reset previous character
   - If not, check if the previous character is a single operator
   - Check if the current character is a single operator or the start of a compound operator
   - Handle special case for the last character in the file
6. Check if the last character was a single operator
7. Display the total operator count
8. Close the file

### Control Flow
```
Main → Get filename → Open file → 
Initialize variables → Read characters → 
Check for operators → Count operators → 
Handle last character → Display results → Close file
```

## Code Explanation

### Operator Detection Strategy
The program uses a two-step approach:
1. First, it tries to match compound operators (like `==`, `!=`, etc.)
2. If no compound operator is found, it checks for single-character operators

### Character Processing
The program maintains a `prevCh` variable to keep track of the previous character:
- This allows it to check for two-character compound operators
- Special care is taken to avoid double-counting operators
- The `prevCh` is reset to `'\0'` after processing a compound operator

### File Reading
The program uses `fgetc()` to read characters one by one:
- This provides fine-grained control over character processing
- It handles the end-of-file condition properly
- It manages the lookahead for potential compound operators

## Execution Commands

Compile:
```bash
gcc operator_count.c -o operator_count
```

Run:
```bash
./operator_count
# Then enter filename when prompted
```

## Sample Input File (test.c)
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

## Sample Output
```
Enter the filename: test.c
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
Total number of operators in the file: 10
```

## Time Complexity
- O(n) where n is the number of characters in the file
- Single pass through the file
- Constant time operations for each character

## Space Complexity
- O(1) - Uses only a fixed amount of additional memory
- Variables and buffers have constant size

## Possible Improvements
1. Add support for more operators (bitwise, ternary, etc.)
2. Count occurrences of each operator separately
3. Handle comments in the code to avoid counting operators in comments
4. Add support for string literals to avoid counting operators in strings
5. Export results to a file
6. Improve error handling for very large files
7. Add option to ignore certain types of operators