#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;

    int fd1 = 0; // stdin
    int maxfd = fd1;

    FD_ZERO(&read_fds);
    FD_SET(fd1, &read_fds);

    printf("Dang cho du lieu...\n");

    int ret = select(maxfd + 1, &read_fds, NULL, NULL, NULL);

    if (ret < 0) {
        perror("select loi");
        return 1;
    }

    for (int i = 0; i <= maxfd; i++) {
        if (FD_ISSET(i, &read_fds)) {
            printf("FD %d san sang!\n", i);
        }
    }

    return 0;
}