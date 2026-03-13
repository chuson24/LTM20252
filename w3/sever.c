#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int listenfd, connfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];
    int n;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(listenfd);
        return 1;
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        close(listenfd);
        return 1;
    }

    printf("Server dang lang nghe tai cong %d...\n", PORT);

    client_len = sizeof(client_addr);
    connfd = accept(listenfd, (struct sockaddr *)&client_addr, &client_len);
    if (connfd < 0) {
        perror("accept");
        close(listenfd);
        return 1;
    }

    if (inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip)) == NULL) {
        perror("inet_ntop");
        close(connfd);
        close(listenfd);
        return 1;
    }

    printf("Client da ket noi tu IP: %s, port: %d\n",
           client_ip, ntohs(client_addr.sin_port));

    memset(buffer, 0, sizeof(buffer));
    n = read(connfd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
        perror("read");
        close(connfd);
        close(listenfd);
        return 1;
    }

    printf("Thong diep nhan duoc tu client: %s\n", buffer);

    strcpy(buffer, "Server da nhan duoc thong diep.");
    if (write(connfd, buffer, strlen(buffer)) < 0) {
        perror("write");
        close(connfd);
        close(listenfd);
        return 1;
    }

    close(connfd);
    close(listenfd);

    return 0;
}