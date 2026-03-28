#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;
    int sockfd = 0; // stdin

    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);

    struct timeval timeout;
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    printf("Dang cho du lieu...\n");

    int ready = select(sockfd + 1, &read_fds, NULL, NULL, &timeout);

    if (ready < 0) {
        perror("select loi");
        return 1;
    } 
    else if (ready == 0) {
        printf("Timeout - khong co socket nao san sang\n");
    } 
    else {
        printf("%d socket san sang\n", ready);

        if (FD_ISSET(sockfd, &read_fds)) {
            printf("stdin san sang\n");

            char buf[100];
            int n = read(sockfd, buf, sizeof(buf)-1);
            if (n > 0) {
                buf[n] = '\0';
                printf("Ban vua nhap: %s", buf);
            }
        }
    }

    return 0;
}