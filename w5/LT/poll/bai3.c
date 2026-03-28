#include <stdio.h>
#include <unistd.h>
#include <poll.h>

int main() {
    struct pollfd fds[2];

    int sockfd1 = 0;
    int sockfd2 = 1;

    fds[0].fd = sockfd1;
    fds[0].events = POLLIN;

    fds[1].fd = sockfd2;
    fds[1].events = POLLIN;

    int ret = poll(fds, 2, 11110);

    if (ret < 0) {
        perror("poll loi");
        return 1;
    } 
    else if (ret == 0) {
        printf("timeout\n");
    } 
    else {
        for (int i = 0; i < 2; i++) {
            if (fds[i].revents & POLLIN) {
                printf("fd %d co du lieu\n", fds[i].fd);
            }
        }
    }

    return 0;
}