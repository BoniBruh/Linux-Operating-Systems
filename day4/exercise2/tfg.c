#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define FILENAME_SIZE 25 // Length of "temp-file-NN.tmp" + 1 for null terminator

void create_temp_file(int file_number) {
    char filename[FILENAME_SIZE];
    FILE *file;
    pid_t pid = getpid();
    
    // Generate file name
    snprintf(filename, FILENAME_SIZE, "temp-file-%02d.tmp", file_number);

    // Open file for writing
    file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }

    // Write process ID to file 1000 times
    for (int i = 0; i < 1000; i++) {
        fprintf(file, "%d\n", pid);
    }

    // Close file
    fclose(file);

    // Notify parent process
    printf("File %s created by process %d\n", filename, pid);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s files_count\n", argv[0]);
        return EXIT_FAILURE;
    }

    int files_count = atoi(argv[1]);
    if (files_count <= 0) {
        fprintf(stderr, "Invalid files count\n");
        return EXIT_FAILURE;
    }

    // Create files_count number of files
    for (int i = 1; i <= files_count; i++) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        } else if (pid == 0) {
            // Child process
            create_temp_file(i);
            exit(EXIT_SUCCESS);
        } else {
            // Parent process
            // Wait for child process to complete
            int status;
            waitpid(pid, &status, 0);
            if (!WIFEXITED(status)) {
                fprintf(stderr, "Child process %d exited abnormally\n", pid);
                return EXIT_FAILURE;
            }
        }
    }

    return EXIT_SUCCESS;
}

