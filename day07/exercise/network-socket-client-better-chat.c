#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 256

int main(int argc, char **argv) {
    // Проверка на входните аргументи
    if (argc != 3) {
        printf("Usage: %s <ip_address> <port_number>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Създаване на сокет
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket Create Error");
        return EXIT_FAILURE;
    }

    // Определяне на адреса на сървъра
    struct in_addr addr;
    inet_aton(argv[1], &addr);
    struct hostent *server = gethostbyaddr(&addr, sizeof(addr), AF_INET);
    if (server == NULL) {
        perror("Host Not Found Error");
        return EXIT_FAILURE;
    }

    // Настройка на адреса на сървъра
    struct sockaddr_in serv_addr;
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    strncpy((char *)&serv_addr.sin_addr.s_addr, (char *)server->h_addr, server->h_length);
    serv_addr.sin_port = htons(atoi(argv[2]));

    // Свързване със сървъра
    if (connect(sock, (const struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Socket Connect Error");
        return EXIT_FAILURE;
    }

    // Обмен на съобщения със сървъра
    char buf[BUF_SIZE];
    while (1) {
        printf("Write a message and press [Enter] to send (type !quit to exit):\n");
        memset(buf, 0, BUF_SIZE);
        fgets(buf, BUF_SIZE - 1, stdin);

        if (write(sock, buf, strlen(buf)) < 0) {
            perror("Socket Write Error");
            break;
        }

        if (strcmp(buf, "!quit\n") == 0) {
            printf("Quitting...\n");
            break;
        }

        memset(buf, 0, BUF_SIZE);
        if (read(sock, buf, BUF_SIZE - 1) < 0) {
            perror("Socket Read Error");
            break;
        }

        printf("Received from server: %s\n", buf);
    }

    // Затваряне на сокета
    close(sock);
    return EXIT_SUCCESS;
}
