#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Đọc dữ liệu từ client
    bytes_read = read(client_socket, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("Lỗi đọc dữ liệu");
        close(client_socket);
        exit(EXIT_FAILURE);
    }

    // In dữ liệu nhận được từ client
    printf("Dữ liệu nhận được: %s\n", buffer);

    // Gửi phản hồi lại cho client
    const char *response = "Dữ liệu đã được nhận";
    write(client_socket, response, strlen(response));

    // Đóng kết nối với client
    close(client_socket);
    printf("Đóng kết nối với client\n");
    exit(EXIT_SUCCESS);
}

void reap_zombie(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(){
    int sever_clock, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pid_t pid;

    signal(SIGCHLD, reap_zombie); // Thiết lập signal handler để xử lý tiến trình con chết
    // Tạo socket
    sever_clock = socket(AF_INET, SOCK_STREAM, 0);
    if (sever_clock < 0) {
        perror("Lỗi tạo socket");
        exit(EXIT_FAILURE);
    }

    // Cấu hình địa chỉ server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Gắn socket với địa chỉ
    if (bind(sever_clock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Lỗi bind socket");
        close(sever_clock);
        exit(EXIT_FAILURE);
    }
    if(listen(sever_clock, 5) < 0) {
        perror("Lỗi listen");
        close(sever_clock);
        exit(EXIT_FAILURE);
    }
    printf("Server đang lắng nghe trên cổng %d...\n", PORT);

    while (1) {
        // Chấp nhận kết nối từ client
        client_socket = accept(sever_clock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Lỗi chấp nhận kết nối");
            continue;
        }
        printf("Kết nối mới từ %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Tạo tiến trình con để xử lý client
        pid = fork();
        if (pid < 0) {
            perror("Lỗi fork");
            close(client_socket);
            continue;
        } else if (pid == 0) {
            // Tiến trình con xử lý client
            close(sever_clock); // Đóng socket server trong tiến trình con
            handle_client(client_socket);
        } else {
            // Tiến trình cha tiếp tục chấp nhận kết nối mới
            close(client_socket); // Đóng socket client trong tiến trình cha
        }
    }

    close(sever_clock);
    return 0;
    
}

