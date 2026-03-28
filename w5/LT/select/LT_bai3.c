#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main () {
    fd_set read_fds;

    FD_ZERO(&read_fds); // Khởi tạo fd_set
    FD_SET(3, &read_fds); // Thêm socket 3 
    FD_SET(4, &read_fds); // Thêm socket 4 

    int sock_fd = 3;
    if (FD_ISSET(sock_fd, &read_fds)) {
        printf("Socket %d co du lieu de doc\n", sock_fd);
    } else {
        printf("Socket %d khong co du lieu de doc\n", sock_fd);
    }

    FD_CLR(3, &read_fds); // Xóa socket 3 khỏi fd_set

    int test_fd = 3;
    if (FD_ISSET(test_fd, &read_fds)) {
        printf("Socket %d co du lieu de doc\n", test_fd);
    } else {
        printf("Socket %d khong co du lieu de doc (da xoa)\n", test_fd);
    }

}