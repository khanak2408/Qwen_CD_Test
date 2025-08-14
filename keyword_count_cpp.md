# C++ Keyword Counter

## Overview
This C++ program counts the total number of C++ keywords in a given file. It reads the file word by word, cleans each word to extract only alphabetic characters, and checks if the cleaned word is a C++ keyword.

## Program Logic

### Data Structures
- `std::set<std::string> keywords`: Set containing all C++ keywords for efficient lookup
- `std::ifstream file`: File stream for reading the input file
- `std::string word`: Temporary storage for each word read from the file
- `std::string cleanWord`: Storage for the cleaned version of each word

### Key Functions

#### isKeyword(std::string str)
Checks if a given string is a C++ keyword:
- Contains a predefined set of C++ keywords
- Uses `std::set::find()` for O(log n) lookup time
- Returns `true` if the string is found in the keywords set, `false` otherwise

#### extractWord(std::string str)
Extracts only alphabetic characters from a string:
- Iterates through each character in the input string
- Appends only alphabetic characters (using `isalpha()`) to the result string
- Returns the cleaned string containing only letters

### Algorithm
1. Prompt user for filename
2. Open the file for reading
3. Initialize keyword counter to zero
4. Read the file word by word using `file >> word`
5. For each word:
   - Extract only alphabetic characters using `extractWord()`
   - Check if the cleaned word is a keyword using `isKeyword()`
   - If it is a keyword, increment the counter and display the keyword
6. Display the total keyword count
7. Close the file

### Control Flow
```
Main → Get filename → Open file → 
Initialize counter → Read words → 
Clean & check each word → Count keywords → 
Display results → Close file
```

## Code Explanation

### Keyword Storage
The program uses a `std::set` to store keywords because:
- Set lookup is O(log n) which is efficient
- Automatically handles duplicates
- Provides a clean way to check membership

### Word Extraction
The `extractWord()` function handles cases where words might have punctuation attached:
- For example, "int;" becomes "int"
- For example, "(return)" becomes "return"

### File Reading
The program uses `ifstream` with the extraction operator (`>>`) which:
- Automatically handles whitespace separation
- Reads one word at a time
- Is efficient for this use case

## Execution Commands

Compile:
```bash
g++ keyword_count_cpp.cpp -o keyword_count_cpp
```

Run:
```bash
./keyword_count_cpp
# Then enter filename when prompted
```

## Sample Input File (test.cpp)
```cpp
#include <iostream>
using namespace std;

int main() {
    int a = 10;
    if (a > 5) {
        cout << "Hello World!" << endl;
        return 0;
    }
}
```

## Sample Output
```
Enter the filename: test.cpp
Found keyword: int
Found keyword: int
Found keyword: if
Found keyword: return
Total number of keywords in the file: 4
```

## Time Complexity
- O(n * m * log k) where:
  - n = number of words in the file
  - m = average length of words
  - k = number of keywords in the set (constant)
- The log k factor comes from the set lookup operation

## Space Complexity
- O(k) for storing the keywords set (constant)
- O(m) for temporary string storage where m is the length of the longest word

## Possible Improvements
1. Add support for C++11/14/17/20 keywords
2. Handle preprocessor directives separately
3. Add case-insensitive matching option
4. Count occurrences of each keyword separately
5. Export results to a file
6. Add support for comments in the code
7. Improve word extraction to handle more complex cases