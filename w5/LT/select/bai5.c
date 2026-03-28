#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main() {
    fd_set read_fds;
    int sockfd = 0; // dùng stdin để demo (dễ test)

    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);
    printf("Dang cho du lieu trong 5s...\n");

    struct timeval timeout;
    timeout.tv_sec = 5; // thời gian chờ tối đa là 5 gi
    timeout.tv_usec = 0;

    select(sockfd + 1, &read_fds, NULL, NULL, &timeout);
    
    if (FD_ISSET(sockfd, &read_fds)) {
            printf("Co du lieu de doc!\n");

            char buf[100];
            read(sockfd, buf, sizeof(buf));
        }
    return 0;
}