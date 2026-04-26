#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>

#define SHARED_MEMORY_NAME "/double_mem"
#define SEMAPHORE_NAME "/double_sem"
#define MESSAGE_SIZE 256

struct shared_memory {
    char messages[2][MESSAGE_SIZE];
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <client_number>\n", argv[0]);
        exit(1);
    }

    int client_number = atoi(argv[1]);
    if (client_number != 1 && client_number != 2) {
        fprintf(stderr, "Client number must be 1 or 2.\n");
        exit(1);
    }

    int index = client_number - 1;

    int shm_fd;
    struct shared_memory *shared_mem;
    sem_t *semaphore;

    // Open shared memory
    shm_fd = shm_open(SHARED_MEMORY_NAME, O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(1);
    }

    // Map shared memory in the process space
    shared_mem = mmap(0, sizeof(struct shared_memory), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shared_mem == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    // Open semaphore
    semaphore = sem_open(SEMAPHORE_NAME, 0);
    if (semaphore == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    char input[MESSAGE_SIZE];
    while (1) {
        // Wait for the semaphore to access shared memory
        sem_wait(semaphore);

        // Print the current message from shared memory
        printf("Received: %s\n", shared_mem->messages[index]);

        // Release the semaphore
        sem_post(semaphore);

        // Get input from the user
        if (fgets(input, MESSAGE_SIZE, stdin) == NULL) {
            break;
        }
        // Remove newline character
        input[strlen(input) - 1] = '\0';

        // Exit on 'q'
        if (strcmp(input, "q") == 0) {
            break;
        }

        // Wait for the semaphore to update shared memory
        sem_wait(semaphore);

        // Update shared memory with the new message
        strcpy(shared_mem->messages[index], input);

        // Release the semaphore
        sem_post(semaphore);
    }

    // Cleanup
    munmap(shared_mem, sizeof(struct shared_memory));
    close(shm_fd);
    sem_close(semaphore);

    return 0;
}
