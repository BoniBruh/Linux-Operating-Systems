#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define FILENAME "temp-file-plus.tmp"
#define MAX_PID_SEQ 1000

void create_temp_file(int pid_seq_start, int pid_seq_end) {
    FILE *file;
    pid_t pid = getpid();
    
    // Open file for appending
    file = fopen(FILENAME, "a");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Write process ID sequence to file
    for (int i = pid_seq_start; i <= pid_seq_end; i++) {
        for (int j = 0; j < MAX_PID_SEQ; j++) {
            fprintf(file, "%d\n", pid);
        }
    }

    // Close file
    fclose(file);

    // Notify parent process
    printf("Process %d wrote its sequence to %s\n", pid, FILENAME);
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

    // Calculate the number of process IDs per file
    int pids_per_file = MAX_PID_SEQ / files_count;

    // Create the file for writing
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create files_count number of child processes
    for (int i = 0; i < files_count; i++) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        } else if (pid == 0) {
            // Child process
            int pid_seq_start = i * pids_per_file + 1;
            int pid_seq_end = (i + 1) * pids_per_file;
            create_temp_file(pid_seq_start, pid_seq_end);
            fclose(file);  // Child process doesn't need the file anymore
            exit(EXIT_SUCCESS);
        }
    }

    // Wait for all child processes to complete
    for (int i = 0; i < files_count; i++) {
        int status;
        wait(&status);
        if (!WIFEXITED(status)) {
            fprintf(stderr, "Child process exited abnormally\n");
            return EXIT_FAILURE;
        }
    }

    fclose(file);  // Close the file in the parent process
    return EXIT_SUCCESS;
}
