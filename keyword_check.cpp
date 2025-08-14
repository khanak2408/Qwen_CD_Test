#include <iostream>
#include <string>
#include <set>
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

int main() {
    string input;
    
    cout << "Enter a string to check if it's a keyword: ";
    cin >> input;
    
    if (isKeyword(input)) {
        cout << "'" << input << "' is a keyword." << endl;
    } else {
        cout << "'" << input << "' is not a keyword." << endl;
    }
    
    return 0;
}