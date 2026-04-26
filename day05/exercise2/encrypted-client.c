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

    printf("Client connecting to server...\n");

    fd = open(FIFO_FILE, O_RDONLY);

    while (1) {
        read(fd, buffer, sizeof(buffer));
        printf("Client received: %s", buffer);
    }

    close(fd);

    return 0;
}
