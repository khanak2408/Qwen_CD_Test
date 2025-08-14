# Keyword Checker Program

## Overview
This C++ program checks whether a given string is a C++ keyword. It maintains a set of all C++ keywords and uses set lookup to determine if the input string is a keyword.

## Code Explanation

### Class Structure
The program uses a `KeywordChecker` class that encapsulates the keyword checking functionality:

1. **Private Members**:
   - `keywords`: A `std::set` containing all C++ keywords as strings.

2. **Constructor**:
   - Initializes the `keywords` set with all C++ keywords.

3. **isKeyword Method**:
   - Takes a string as input.
   - Uses the `find` method of `std::set` to check if the string exists in the set.
   - Returns `true` if the string is found (is a keyword), `false` otherwise.

### Main Function
- Creates an instance of `KeywordChecker`.
- Prompts the user to enter a string.
- Calls the `isKeyword` method to check if the input is a keyword.
- Displays the appropriate message based on the result.

## Control Flow
1. Program starts and initializes the `KeywordChecker` object.
2. Prompts user for input.
3. Reads the input string.
4. Checks if the string is in the keywords set.
5. Outputs whether the string is a keyword or not.

## Execution Commands
```bash
g++ -o keyword_check keyword_check.cpp
./keyword_check
```

## How to Use
1. Compile the program using `g++`.
2. Run the executable.
3. Enter a string when prompted.
4. The program will output whether the string is a C++ keyword.

## Implementation Details
- Uses `std::set` for O(log n) lookup time.
- Contains all standard C++ keywords as of C++11.
- Case-sensitive matching.

## Example Run
```
Enter a string to check if it's a C++ keyword: int
int is a C++ keyword.

Enter a string to check if it's a C++ keyword: hello
hello is not a C++ keyword.
```