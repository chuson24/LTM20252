#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;
    int sockfd = 0; // demo: dùng stdin luôn

    while (1) {
        FD_ZERO(&read_fds);

        FD_SET(0, &read_fds);        // stdin
        FD_SET(sockfd, &read_fds);  // socket (demo)

        int maxfd = (sockfd > 0) ? sockfd : 0;

        printf("Dang cho stdin hoac socket...\n");

        int ret = select(maxfd + 1, &read_fds, NULL, NULL, NULL);

        if (ret < 0) {
            perror("select loi");
            return 1;
        }

        // kiểm tra stdin
        if (FD_ISSET(0, &read_fds)) {
            char buf[100];
            int n = read(0, buf, sizeof(buf)-1);
            if (n > 0) {
                buf[n] = '\0';
                printf("Nhap tu ban phim: %s", buf);
            }
        }

        // kiểm tra socket
        if (FD_ISSET(sockfd, &read_fds)) {
            char buf[100];
            int n = read(sockfd, buf, sizeof(buf)-1);
            if (n > 0) {
                buf[n] = '\0';
                printf("Du lieu tu socket: %s", buf);
            }
        }
    }

    return 0;
}