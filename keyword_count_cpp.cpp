#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <algorithm>
#include <cctype>
using namespace std;

// Function to check if a string is a keyword
bool isKeyword(string str) {
    // Set of C++ keywords
    set<string> keywords = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof", "static",
        "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while",
        "asm", "bool", "catch", "class", "const_cast", "delete", "dynamic_cast", "explicit",
        "export", "false", "friend", "inline", "mutable", "namespace", "new", "operator",
        "private", "protected", "public", "reinterpret_cast", "static_cast", "template",
        "this", "throw", "true", "try", "typeid", "typename", "using", "virtual",
        "wchar_t"
    };
    
    // Check if the string exists in the set of keywords
    return keywords.find(str) != keywords.end();
}

// Function to extract only alphabetic characters from a string
string extractWord(string str) {
    string result = "";
    for (char c : str) {
        if (isalpha(c)) {
            result += c;
        }
    }
    return result;
}

int main() {
    string filename;
    cout << "Enter the filename: ";
    cin >> filename;
    
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }
    
    string word;
    int keywordCount = 0;
    
    // Read word by word from the file
    while (file >> word) {
        // Extract only alphabetic characters
        string cleanWord = extractWord(word);
        
        // Check if the cleaned word is a keyword
        if (isKeyword(cleanWord)) {
            keywordCount++;
            cout << "Found keyword: " << cleanWord << endl;
        }
    }
    
    file.close();
    
    cout << "Total number of keywords in the file: " << keywordCount << endl;
    
    return 0;
}