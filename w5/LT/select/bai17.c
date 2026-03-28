#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>

int main() {
    fd_set exceptfds;
    int sockfd = 0;

    FD_ZERO(&exceptfds);
    FD_SET(sockfd, &exceptfds);

    struct timeval timeout;
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    int ret = select(sockfd + 1, NULL, NULL, &exceptfds, &timeout);

    if (ret < 0) {
        perror("select loi");
        return 1;
    } 
    else if (ret == 0) {
        printf("timeout\n");
    } 
    else {
        if (FD_ISSET(sockfd, &exceptfds)) {
            printf("co ngoai le tren fd %d\n", sockfd);
        }
    }

    return 0;
}