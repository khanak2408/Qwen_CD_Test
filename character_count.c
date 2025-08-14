#include <stdio.h>
#include <stdlib.h>

int main() {
    char filename[100];
    FILE *file;
    int ch;
    int charCount[256] = {0}; // Array to store count of each character (ASCII)
    int totalChars = 0;
    
    printf("Enter the filename: ");
    scanf("%s", filename);
    
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\\n");
        return 1;
    }
    
    // Read file character by character
    while ((ch = fgetc(file)) != EOF) {
        charCount[ch]++;
        totalChars++;
    }
    
    fclose(file);
    
    // Display character counts
    printf("\\nCharacter occurrence count:\\n");
    printf("Character | Count\\n");
    printf("----------|------\\n");
    
    for (int i = 0; i < 256; i++) {
        if (charCount[i] > 0) {
            if (i == ' ') {
                printf("   SPACE  | %d\\n", charCount[i]);
            } else if (i == '\\n') {
                printf("  NEWLINE | %d\\n", charCount[i]);
            } else if (i == '\\t') {
                printf("   TAB    | %d\\n", charCount[i]);
            } else if (i >= 32 && i <= 126) {
                // Printable ASCII characters
                printf("    %c     | %d\\n", i, charCount[i]);
            } else {
                // Non-printable characters
                printf("   ASCII(%d) | %d\\n", i, charCount[i]);
            }
        }
    }
    
    printf("\\nTotal characters in file: %d\\n", totalChars);
    
    return 0;
}