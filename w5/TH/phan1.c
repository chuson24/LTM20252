#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/select.h>

#define PORT 8888
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket, client_sockets[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    int max_fd, activity;

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(server_fd);
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server dang lang nghe tai cong %d...\n", PORT);

    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);

        FD_SET(server_fd, &read_fds);
        max_fd = server_fd;

        for (int i = 0; i < MAX_CLIENTS; i++) {
            int sd = client_sockets[i];
            if (sd > 0) {
                FD_SET(sd, &read_fds);
            }
            if (sd > max_fd) {
                max_fd = sd;
            }
        }

        activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("select");
            break;
        }

        if (FD_ISSET(server_fd, &read_fds)) {
            client_len = sizeof(client_addr);
            new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
            if (new_socket < 0) {
                perror("accept");
                continue;
            }

            printf("Client moi ket noi: socket=%d, ip=%s, port=%d\n",
                   new_socket,
                   inet_ntoa(client_addr.sin_addr),
                   ntohs(client_addr.sin_port));

            int added = 0;
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = new_socket;
                    added = 1;
                    break;
                }
            }

            if (!added) {
                char *msg = "Server day, khong the them client moi.\n";
                send(new_socket, msg, strlen(msg), 0);
                close(new_socket);
            }
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            int sd = client_sockets[i];

            if (sd > 0 && FD_ISSET(sd, &read_fds)) {
                int bytes_read = recv(sd, buffer, BUFFER_SIZE - 1, 0);

                if (bytes_read <= 0) {
                    if (bytes_read == 0) {
                        printf("Client socket %d da ngat ket noi\n", sd);
                    } else {
                        perror("recv");
                    }

                    close(sd);
                    client_sockets[i] = 0;
                } else {
                    buffer[bytes_read] = '\0';
                    printf("Nhan tu socket %d: %s", sd, buffer);

                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        int other_sd = client_sockets[j];
                        if (other_sd > 0 && other_sd != sd) {
                            send(other_sd, buffer, strlen(buffer), 0);
                        }
                    }
                }
            }
        }
    }

    close(server_fd);
    return 0;
}