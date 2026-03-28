#include <stdio.h>
#include <unistd.h>
#include <poll.h>

int main() {
    struct pollfd fds[2];

    fds[0].fd = 0;
    fds[0].events = POLLIN;

    fds[1].fd = 1;
    fds[1].events = POLLIN;

    int ret = poll(fds, 2, 10000);

    if (ret < 0) {
        perror("poll loi");
        return 1;
    }

    for (int i = 0; i < 2; i++) {
        if (fds[i].revents & POLLIN) {
            printf("Socket %d co du lieu\n", fds[i].fd);
        }
    }

    return 0;
}