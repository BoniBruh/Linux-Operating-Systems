#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define TEMP_FILE "temp_file.tmp"

void generate_file(int process_id, int files_count) {
    FILE *file;

    // Open file for appending
    file = fopen(TEMP_FILE, "a");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    // Write process ID to the file
    for (int i = 0; i < 1000; ++i) {
        fprintf(file, "pid_file_%d\n", process_id);
    }

    // Close the file
    fclose(file);

    // Print notification
    printf("Process ID %d appended to %s.\n", process_id, TEMP_FILE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s processes_count\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int processes_count = atoi(argv[1]);

    // Remove previous temp file if exists
    remove(TEMP_FILE);

    // Generate files
    for (int i = 1; i <= processes_count; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) { // Child process
            generate_file(i, processes_count);
            exit(EXIT_SUCCESS);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < processes_count; ++i) {
        if (wait(NULL) == -1) {
            perror("wait");
            exit(EXIT_FAILURE);
        }
    }

    return EXIT_SUCCESS;
}
