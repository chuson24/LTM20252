#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/select.h>
#include <unistd.h>

int main() {
    int sockfd1 = 2;
    int sockfd2 = 3;
    fd_set read_fds;

    FD_ZERO(&read_fds);
    FD_SET(sockfd1, &read_fds);
    FD_SET(sockfd2, &read_fds);
    printf("Dang cho du lieu...\n");

    int maxfd = (sockfd1 > sockfd2) ? sockfd1 : sockfd2;

    select(maxfd + 1, &read_fds, NULL, NULL, NULL);
    
    if (FD_ISSET(sockfd1, &read_fds)) {
            printf("Co du lieu de doc tu sockfd1!\n");
    }
    if (FD_ISSET(sockfd2, &read_fds)) {
            printf("Co du lieu de doc tu sockfd2!\n");

            char buf[100];
            read(sockfd2, buf, sizeof(buf));
        }
    return 0;
}