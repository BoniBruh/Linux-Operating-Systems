#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO_FILE "./encrypted-chat-fifo"

int main() {
    int fd;
    char buffer[256];

    mkfifo(FIFO_FILE, 0666);
    printf("Server waiting for client...\n");

    fd = open(FIFO_FILE, O_WRONLY);

    while (1) {
        printf("Server: ");
        fgets(buffer, sizeof(buffer), stdin);
        write(fd, buffer, strlen(buffer) + 1);
    }

    close(fd);
    unlink(FIFO_FILE);

    return 0;
}
