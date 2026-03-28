#include <stdio.h>
#include <unistd.h>
#include <poll.h>

int main() {
    struct pollfd fds[1];

    fds[0].fd = 0;
    fds[0].events = POLLIN;

    int ret = poll(fds, 1, 5000);

    if (ret == -1) {
        perror("poll error");
    } 
    else if (ret == 0) {
        printf("Timeout, khong co du lieu\n");
    } 
    else {
        if (fds[0].revents & POLLIN) {
            printf("Co du lieu tu stdin\n");
        }
    }

    return 0;
}