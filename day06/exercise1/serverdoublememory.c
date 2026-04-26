#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

#define SHARED_MEMORY_NAME "/double_mem"
#define SEMAPHORE_NAME "/double_sem"
#define MESSAGE_SIZE 256
#define MAX_CLIENTS 2

struct shared_memory {
    char messages[MAX_CLIENTS][MESSAGE_SIZE];
};

int main() {
    int shm_fd;
    struct shared_memory *shared_mem;
    sem_t *semaphore;

    // Create shared memory
    shm_fd = shm_open(SHARED_MEMORY_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(1);
    }

    // Size the shared memory
    if (ftruncate(shm_fd, sizeof(struct shared_memory)) == -1) {
        perror("ftruncate");
        exit(1);
    }

    // Map shared memory in the process space
    shared_mem = mmap(0, sizeof(struct shared_memory), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shared_mem == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    // Create a semaphore for synchronization
    semaphore = sem_open(SEMAPHORE_NAME, O_CREAT, 0666, 1);
    if (semaphore == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    // Initialize messages for both clients
    strcpy(shared_mem->messages[0], "Hello, Client 1!");
    strcpy(shared_mem->messages[1], "Hello, Client 2!");

    // Main loop to monitor and respond to client messages
    while (1) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            // Wait for the semaphore to access shared memory
            sem_wait(semaphore);

            // Check for updates in the message and respond
            if (strcmp(shared_mem->messages[i], "Hello, Client 1!") != 0 &&
                strcmp(shared_mem->messages[i], "Hello, Client 2!") != 0) {
                printf("Client %d sent: %s\n", i + 1, shared_mem->messages[i]);
                strcat(shared_mem->messages[i], " Confirmed!");
                printf("Response: %s\n", shared_mem->messages[i]);
            }

            // Release the semaphore
            sem_post(semaphore);
        }
        sleep(1); // To prevent busy-waiting
    }

    // Cleanup
    munmap(shared_mem, sizeof(struct shared_memory));
    close(shm_fd);
    shm_unlink(SHARED_MEMORY_NAME);
    sem_close(semaphore);
    sem_unlink(SEMAPHORE_NAME);

    return 0;
}
