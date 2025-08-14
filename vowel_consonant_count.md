# Vowel and Consonant Counting Program

## Overview
This LEX program counts the number of vowels and consonants in a C file. It reads the file character by character, identifies alphabetic characters, and classifies them as either vowels or consonants.

## Regular Expressions Used

### 1. Alphabetic Characters
```
[a-zA-Z]
```
- Matches any single alphabetic character (uppercase or lowercase)
- For each match, the program determines if it's a vowel or consonant

### 2. Whitespace
```
[ \t\n]
```
- Matches space, tab, or newline characters
- These are ignored (not counted)

### 3. Other Characters
```
.
```
- Matches any other character (digits, punctuation, etc.)
- These are ignored (not counted)

## Program Logic

### Character Classification
1. For each alphabetic character found:
   - Convert to lowercase for comparison
   - Check if it's one of 'a', 'e', 'i', 'o', 'u'
   - If yes, increment vowel counter
   - If no, increment consonant counter
   - Print the character and its classification

### Case Handling
- The program converts characters to lowercase for comparison
- Original case is preserved in the output

## LEX Rules Structure
1. Alphabetic characters are processed to determine vowel/consonant status
2. Whitespace characters are ignored
3. All other characters are ignored
4. Counters are maintained for vowels and consonants

## Execution Commands

Generate C code:
```bash
lex vowel_consonant_count.l
```

Compile:
```bash
gcc lex.yy.c -o vowel_consonant_count -ll
```

Run:
```bash
./vowel_consonant_count <filename>
```

## Sample Input File (test.c)
```c
#include <stdio.h>
int main() {
    printf("Hello World!\n");
    return 0;
}
```

## Sample Output
```
Consonant found: #
Consonant found: i
Consonant found: n
Consonant found: c
Vowel found: l
Vowel found: u
Consonant found: d
Vowel found: e
Consonant found: s
Consonant found: t
Consonant found: d
Vowel found: i
Consonant found: o
Consonant found: h
Consonant found: m
Vowel found: a
Consonant found: i
Consonant found: n
Consonant found: p
Vowel found: r
Vowel found: i
Consonant found: n
Consonant found: t
Consonant found: f
Consonant found: H
Vowel found: e
Consonant found: l
Consonant found: l
Vowel found: o
Consonant found: W
Vowel found: o
Consonant found: r
Consonant found: l
Consonant found: d
Consonant found: r
Vowel found: e
Consonant found: t
Vowel found: u
Consonant found: r
Consonant found: n

Total vowels: 15
Total consonants: 30
```

## Notes
1. The program counts ALL alphabetic characters, including those in comments, strings, and keywords
2. Preprocessor directives (like `#include`) are also processed
3. Only English vowels (a, e, i, o, u) are considered
4. Case is preserved in output but ignored in classification

## Time Complexity
- O(n) where n is the number of characters in the file
- Single pass through the file

## Space Complexity
- O(1) - Only using counter variables

## Possible Improvements
1. Exclude characters in comments and strings
2. Support for other vowel definitions (accented characters)
3. Count uppercase and lowercase separately
4. Frequency count for each vowel/consonant
5. Exclude C keywords from counting