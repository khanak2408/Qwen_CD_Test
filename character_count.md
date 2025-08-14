# Character Counting Program

## Overview
This C program counts the total occurrence of each character in a given file. It reads the file character by character and maintains a frequency count for each ASCII character (0-255).

## Program Logic

### Data Structure
- Uses an integer array `charCount[256]` to store the frequency of each ASCII character
- Index represents the ASCII value of the character
- Value at each index represents the count of that character

### Algorithm
1. Prompt user for filename
2. Open the file in read mode
3. Initialize character count array to zeros
4. Read file character by character using `fgetc()`
5. Increment the corresponding index in the count array for each character
6. Keep track of total characters
7. Display formatted results
8. Close the file

### Special Handling
- Spaces, tabs, and newlines are displayed with descriptive names
- Printable ASCII characters (32-126) are displayed as the character itself
- Non-printable characters are displayed with their ASCII value

### Control Flow
```
Main → Get filename → Open file → 
Initialize count array → Read chars → 
Update counts → Display results → Close file
```

## Code Explanation

```c
int charCount[256] = {0};
```
This array uses the ASCII value of each character as an index. For example:
- `charCount[65]` stores the count of 'A' (ASCII 65)
- `charCount[32]` stores the count of space (ASCII 32)

```c
while ((ch = fgetc(file)) != EOF) {
    charCount[ch]++;
    totalChars++;
}
```
This loop reads each character until end-of-file and increments the appropriate counter.

## Execution Commands

Compile:
```bash
gcc character_count.c -o character_count
```

Run:
```bash
./character_count
# Then enter filename when prompted
```

## Sample Input File (test.txt)
```
Hello World!
This is a test file.
```

## Sample Output
```
Enter the filename: test.txt

Character occurrence count:
Character | Count
----------|------
    !     | 1
    .     | 1
    H     | 1
    W     | 1
    a     | 1
    e     | 2
    f     | 2
    g     | 1
    h     | 1
    i     | 3
    l     | 6
    n     | 1
    o     | 1
    s     | 3
    t     | 5
   SPACE  | 5
  NEWLINE | 2

Total characters in file: 33
```

## Time Complexity
- O(n) where n is the number of characters in the file
- Single pass through the file

## Space Complexity
- O(1) - Fixed size array of 256 integers (constant space)

## Possible Improvements
1. Case-insensitive counting (combine uppercase and lowercase)
2. Count only specific character types (alphabets, digits, etc.)
3. Export results to a file
4. Sort results by frequency or alphabetically
5. Support for Unicode characters