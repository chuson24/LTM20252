#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;
    int sockfd = 0; // stdin

    int timeout_sec = 5;

    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(sockfd, &read_fds);

        struct timeval timeout;
        timeout.tv_sec = timeout_sec;
        timeout.tv_usec = 0;

        printf("Cho du lieu trong %d giay...\n", timeout_sec);

        int ret = select(sockfd + 1, &read_fds, NULL, NULL, &timeout);

        if (ret < 0) {
            perror("select loi");
            return 1;
        } 
        else if (ret == 0) {
            printf("Timeout!\n");

            // giảm timeout mỗi lần
            if (timeout_sec > 1)
                timeout_sec--;
        } 
        else {
            if (FD_ISSET(sockfd, &read_fds)) {
                char buf[100];
                int n = read(sockfd, buf, sizeof(buf)-1);
                if (n > 0) {
                    buf[n] = '\0';
                    printf("Ban vua nhap: %s", buf);
                }
            }

            // reset timeout lại 5 giây
            timeout_sec = 5;
        }
    }

    return 0;
}