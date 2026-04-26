#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <fcntl.h>

#define BUF_SIZE 256
#define MAX_CLIENTS 5

typedef struct {
    int sock;
    int id;
    int has_sent;
} Client;

Client clients[MAX_CLIENTS];
int num_clients = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;
int current_turn = 0;
int polite_mode = 0;
int sock_server;
int server_running = 1;
FILE *log_file;

void *handle_client(void *arg);
void stop_server();

int main(int argc, char **argv) {
    // Parse arguments for polite mode
    int port;
    if (argc < 2 || argc > 3) {
        printf("Usage: %s <port_number> [-p]\n", argv[0]);
        return EXIT_FAILURE;
    }
    port = atoi(argv[1]);
    if (argc == 3 && strcmp(argv[2], "-p") == 0) {
        polite_mode = 1;
    }

    // Open chat log file
    log_file = fopen("chat.log", "a");
    if (log_file == NULL) {
        perror("Failed to open chat.log");
        return EXIT_FAILURE;
    }

    // Create server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Socket Create Error");
        return EXIT_FAILURE;
    }

    // Set server address
    struct sockaddr_in server_address;
    memset((char *)&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(port);

    // Bind and listen
    if (bind(sock_server, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Socket Bind Error");
        return EXIT_FAILURE;
    }
    if (listen(sock_server, 5) != 0) {
        perror("Socket Listen Error");
        return EXIT_FAILURE;
    }

    // Handle multiple clients
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    pthread_t client_threads[MAX_CLIENTS];

    while (server_running) {
        int sock_client = accept(sock_server, (struct sockaddr *)&client_address, &client_len);
        if (sock_client < 0) {
            perror("Accept Socket Error");
            continue;
        }

        // Create a thread for the client
        pthread_mutex_lock(&clients_mutex);
        if (num_clients >= MAX_CLIENTS) {
            printf("Max clients reached. Connection refused.\n");
            close(sock_client);
        } else {
            clients[num_clients].sock = sock_client;
            clients[num_clients].id = num_clients;
            clients[num_clients].has_sent = 0;
            pthread_create(&client_threads[num_clients], NULL, handle_client, &clients[num_clients]);
            num_clients++;
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    fclose(log_file);
    close(sock_server);
    return EXIT_SUCCESS;
}

void *handle_client(void *arg) {
    Client *client = (Client *)arg;
    int sock_client = client->sock;
    char buf[BUF_SIZE];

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
        fprintf(log_file, "%s\n", buf);
        fflush(log_file);
        
        // Display the message on the server console
        printf("Message from client %d: %s\n", client->id, buf);

        // Handle polite mode
        if (polite_mode) {
            pthread_mutex_lock(&clients_mutex);
            if (client->id != current_turn) {
                // Client sent out of turn; notify and skip processing
                write(sock_client, "Not your turn", 13);
                pthread_mutex_unlock(&clients_mutex);
                continue;
            }

            // Update the current turn
            current_turn = (current_turn + 1) % num_clients;
            pthread_mutex_unlock(&clients_mutex);
        }

        if (strcmp(buf, "!quit\n") == 0) {
            printf("Client requested to quit.\n");
            break;
        }
        if (strcmp(buf, "!quitserver\n") == 0) {
            printf("Client requested server to quit.\n");
            stop_server();
            break;
        }
        if (write(sock_client, "OK", 2) < 0) {
            perror("Socket Write Error");
            break;
        }
    }

    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock == sock_client) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
    close(sock_client);
    pthread_exit(NULL);
}

void stop_server() {
    server_running = 0;
    for (int i = 0; i < num_clients; i++) {
        close(clients[i].sock);
    }
}
