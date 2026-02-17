#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // No files specified - print usage and exit with error
    if (argc < 2) {
        printf("wzip: file1 [file2 ...]\n");
        exit(1);
    }
    
    int count = 0;
    char current_char = '\0';
    int first_char = 1;
    
    // Process each file in order
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        
        // Check if file opened successfully
        if (fp == NULL) {
            printf("wzip: cannot open file\n");
            exit(1);
        }
        
        int ch;
        while ((ch = fgetc(fp)) != EOF) {
            if (first_char) {
                // First character ever seen
                current_char = (char)ch;
                count = 1;
                first_char = 0;
            } else if (ch == current_char) {
                // Same character - increment count
                count++;
            } else {
                // Different character - write current run
                fwrite(&count, sizeof(int), 1, stdout);
                fwrite(&current_char, sizeof(char), 1, stdout);
                
                // Start new run
                current_char = (char)ch;
                count = 1;
            }
        }
        
        fclose(fp);
    }
    
    // Write final run (if we processed any characters)
    if (!first_char) {
        fwrite(&count, sizeof(int), 1, stdout);
        fwrite(&current_char, sizeof(char), 1, stdout);
    }
    
    return 0;
}
