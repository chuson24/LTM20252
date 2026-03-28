#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
int main () {
    fd_set read_fds;
     int sockfd = 0; // dùng stdin để demo (dễ test)

    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);
    printf("Dang cho du lieu...\n");

    select(sockfd + 1, &read_fds, NULL, NULL, NULL);

    if (FD_ISSET(sockfd, &read_fds)) {
            printf("Co du lieu de doc!\n");

            char buf[100];
            read(sockfd, buf, sizeof(buf));
        }
    return 0;
}
   