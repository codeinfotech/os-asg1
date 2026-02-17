#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void grep_file(FILE *fp, char *searchterm) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    
    // Read lines using getline for arbitrary length support
    while ((read = getline(&line, &len, fp)) != -1) {
        // Check if searchterm is in the line
        if (strstr(line, searchterm) != NULL) {
            printf("%s", line);
        }
    }
    
    // Free allocated memory
    if (line) {
        free(line);
    }
}

int main(int argc, char *argv[]) {
    // No search term provided - print usage and exit with error
    if (argc < 2) {
        printf("wgrep: searchterm [file ...]\n");
        exit(1);
    }
    
    char *searchterm = argv[1];
    
    // No files specified - read from stdin
    if (argc == 2) {
        grep_file(stdin, searchterm);
    } else {
        // Process each file
        for (int i = 2; i < argc; i++) {
            FILE *fp = fopen(argv[i], "r");
            
            // Check if file opened successfully
            if (fp == NULL) {
                printf("wgrep: cannot open file\n");
                exit(1);
            }
            
            grep_file(fp, searchterm);
            fclose(fp);
        }
    }
    
    return 0;
}
