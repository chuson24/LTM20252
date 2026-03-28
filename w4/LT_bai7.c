#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    int listener = 3;     // ví dụ socket lắng nghe
    int client_sock = 4;  // ví dụ socket client

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork loi\n");
        exit(1);
    } 
    else if (pid == 0) {
        // Tiến trình con
        close(listener);   // đóng socket lắng nghe, vì con không cần dùng

        printf("Tien trinh con xu ly client\n");

        // xử lý client ở đây

        close(client_sock);
    } 
    else {
        // Tiến trình cha
        close(client_sock);   // cha không xử lý client này

        printf("Tien trinh cha tiep tuc lang nghe ket noi moi\n");
    }

    return 0;
}