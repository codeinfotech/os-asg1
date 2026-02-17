#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    // No files specified - exit with code 0
    if (argc == 1) {
        return 0;
    }
    
    char buffer[BUFFER_SIZE];
    
    // Process each file in order
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        
        // Check if file opened successfully
        if (fp == NULL) {
            printf("wcat: cannot open file\n");
            exit(1);
        }
        
        // Read and print line by line
        while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
            printf("%s", buffer);
        }
        
        fclose(fp);
    }
    
    return 0;
}
