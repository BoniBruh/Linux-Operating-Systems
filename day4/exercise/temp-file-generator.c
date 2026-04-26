#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h> // Include the header for wait function

#define FILENAME_SIZE 25 // Increase size to accommodate the longest possible filename "temp-file-NNNNNN.tmp"

void generate_file(int file_num) {
    char filename[FILENAME_SIZE];
    FILE *file;

    // Create filename
    sprintf(filename, "temp-file-%02d.tmp", file_num);

    // Open file for writing
    file = fopen(filename, "w");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    // Write process ID to the file 1000 times
    for (int i = 0; i < 1000; ++i) {
        fprintf(file, "%d\n", getpid());
    }

    // Close the file
    fclose(file);

    // Print notification
    printf("File %s generated.\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s files_count\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int files_count = atoi(argv[1]);

    // Generate files
    for (int i = 1; i <= files_count; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) { // Child process
            generate_file(i);
            exit(EXIT_SUCCESS);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < files_count; ++i) {
        if (wait(NULL) == -1) {
            perror("wait");
            exit(EXIT_FAILURE);
        }
    }

    return EXIT_SUCCESS;
}
