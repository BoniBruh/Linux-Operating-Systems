#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/file.h>

#define LOCK_FILE "file-manipulator.lock"

char* random_word_generator(int min_length, int max_length) {
    // Generate a random length for the word
    int length = min_length + rand() % (max_length - min_length + 1);

    // Characters that can be used in the word
    char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    // Allocate memory for the word
    char* word = (char*)malloc((length + 1) * sizeof(char));

    // Generate the word
    for (int i = 0; i < length; ++i) {
        word[i] = charset[rand() % strlen(charset)];
    }

    word[length] = '\0'; // Add the null terminator

    return word;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <words_count> <min_length> <max_length>\n", argv[0]);
        return 1;
    }

    int words_count = atoi(argv[1]);
    int min_length = atoi(argv[2]);
    int max_length = atoi(argv[3]);

    // Check if lock file exists
    int lock_fd = open(LOCK_FILE, O_WRONLY | O_CREAT, 0644);
    if (lock_fd == -1) {
        perror("Error opening lock file");
        return 1;
    }

    // Try to acquire a lock on the lock file
    if (flock(lock_fd, LOCK_EX | LOCK_NB) == -1) {
        printf("Another process is currently running. Press Enter to try again.\n");
        getchar();
        close(lock_fd);
        return 1;
    }

    // Open the log file
    int fd = open("file-manipulator.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Error opening file");
        close(lock_fd);
        return 1;
    }

    // Generate and write words to the file
    for (int i = 0; i < words_count; ++i) {
        char *word = random_word_generator(min_length, max_length);
        if (strlen(word) > 0) {
            write(fd, word, strlen(word));
            free(word);
            write(fd, " ", 1); // Add a space between words
        }
    }

    // Flush changes to the file
    if (fsync(fd) == -1) {
        perror("Error syncing file");
        close(fd);
        close(lock_fd);
        return 1;
    }

    // Print message and wait for Enter key
    printf("Words generated. Press Enter to unlock the file and display its contents.\n");
    getchar(); // Wait for Enter key

    // Close and unlock the files
    close(fd);
    close(lock_fd);
    remove(LOCK_FILE);

    // Open and print the contents of the file
    FILE *file = fopen("file-manipulator.log", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    printf("\nContents of file-manipulator.log:\n");
    int c;
    while ((c = fgetc(file)) != EOF) {
        putchar(c);
    }
    fclose(file);

    return 0;
}
