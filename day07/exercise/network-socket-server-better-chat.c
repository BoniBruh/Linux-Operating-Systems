#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h> // За нишки

#define BUF_SIZE 256
#define MAX_CLIENTS 5 // Максимален брой едновременни клиенти

void *handle_client(void *arg);

int main(int argc, char **argv) {
    // Проверка на входните аргументи
    if (argc != 2) {
        printf("Usage: %s <port_number>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Създаване на сокет
    int sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Socket Create Error");
        return EXIT_FAILURE;
    }

    // Настройка на адреса на сървъра
    struct sockaddr_in server_address;
    memset((char *)&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(atoi(argv[1]));

    // Привързване на сокета към порта
    if (bind(sock_server, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Socket Bind Error");
        return EXIT_FAILURE;
    }

    // Стартиране на слушането за връзки
    if (listen(sock_server, 5) != 0) {
        perror("Socket Listen Error");
        return EXIT_FAILURE;
    }

    // Подготовка за приемане на множество клиенти
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    pthread_t client_threads[MAX_CLIENTS];
    int num_clients = 0;

    // Приемане на клиенти и стартиране на нишки за обслужване
    while (1) {
        int sock_client = accept(sock_server, (struct sockaddr *)&client_address, &client_len);
        if (sock_client < 0) {
            perror("Accept Socket Error");
            continue;
        }

        // Създаване на нишка за обслужване на клиента
        if (pthread_create(&client_threads[num_clients], NULL, handle_client, (void *)&sock_client) != 0) {
            perror("Thread Create Error");
            close(sock_client);
        } else {
            num_clients++;
            if (num_clients >= MAX_CLIENTS) {
                printf("Maximum clients reached. No longer accepting connections.\n");
                break;
            }
        }
    }

    // Изчакване на всички нишки да приключат
    for (int i = 0; i < num_clients; i++) {
        pthread_join(client_threads[i], NULL);
    }

    close(sock_server);
    return EXIT_SUCCESS;
}

void *handle_client(void *arg) {
    int sock_client = *((int *)arg);
    char buf[BUF_SIZE];

    // Обслужване на клиента
    while (1) {
        memset(buf, 0, BUF_SIZE);
        int bytes_received = read(sock_client, buf, BUF_SIZE - 1);
        if (bytes_received < 0) {
            perror("Socket Read Error");
            break;
        } else if (bytes_received == 0) {
            printf("Client disconnected.\n");
            break;
        }

        buf[bytes_received] = '\0';
        printf("Received message from client: %s\n", buf);

        if (strcmp(buf, "!quit\n") == 0) {
            printf("Client requested to quit.\n");
            break;
        }

        // Изпращане на отговор до клиента
        if (write(sock_client, "OK", 2) < 0) {
            perror("Socket Write Error");
            break;
        }
    }

    // Затваряне на сокета на клиента
    close(sock_client);
    pthread_exit(NULL);
}
