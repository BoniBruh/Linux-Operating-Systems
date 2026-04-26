#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>


#define BUFFER_SIZE 256

int main() {
    int pipefd[2];
    pid_t pid;
    char buffer[BUFFER_SIZE];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {  // Parent process
        close(pipefd[0]);  // Close reading end

        printf("Enter a message: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        // Reverse encryption
        int len = strlen(buffer);
        for (int i = 0; i < len / 2; i++) {
            char temp = buffer[i];
            buffer[i] = buffer[len - i - 1];
            buffer[len - i - 1] = temp;
        }

        write(pipefd[1], buffer, strlen(buffer) + 1);
        close(pipefd[1]);  // Close writing end

        wait(NULL);  // Wait for child process to finish
    } else {  // Child process
        close(pipefd[1]);  // Close writing end

        printf("Received encrypted message: ");
        while (read(pipefd[0], buffer, BUFFER_SIZE) != 0) {
            printf("%s", buffer);
            
            // Reverse decryption
            int len = strlen(buffer);
            for (int i = 0; i < len / 2; i++) {
                char temp = buffer[i];
                buffer[i] = buffer[len - i - 1];
                buffer[len - i - 1] = temp;
            }

            FILE *log_file = fopen("reverse-encryptor-decryptor.log", "a");
            if (log_file != NULL) {
                fprintf(log_file, "%s", buffer);
                fclose(log_file);
            } else {
                perror("fopen");
            }
        }

        printf("\n");
        close(pipefd[0]);  // Close reading end
    }

    return 0;
}
