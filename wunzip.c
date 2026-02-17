#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // No files specified - print usage and exit with error
    if (argc < 2) {
        printf("wunzip: file1 [file2 ...]\n");
        exit(1);
    }
    
    // Process each file in order
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        
        // Check if file opened successfully
        if (fp == NULL) {
            printf("wunzip: cannot open file\n");
            exit(1);
        }
        
        int count;
        char ch;
        
        // Read pairs of (count, character) until EOF
        while (fread(&count, sizeof(int), 1, fp) == 1) {
            if (fread(&ch, sizeof(char), 1, fp) == 1) {
                // Print the character 'count' times
                for (int j = 0; j < count; j++) {
                    printf("%c", ch);
                }
            }
        }
        
        fclose(fp);
    }
    
    return 0;
}
