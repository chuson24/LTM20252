#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;
    int maxfd = 2;   // demo: 0, 1, 2

    FD_ZERO(&read_fds);

    // Ví dụ chỉ theo dõi stdin (fd 0)
    FD_SET(0, &read_fds);

    struct timeval timeout;
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    printf("Dang cho du lieu...\n");

    int ready = select(maxfd + 1, &read_fds, NULL, NULL, &timeout);

    if (ready < 0) {
        perror("select loi");
        return 1;
    } 
    else if (ready == 0) {
        printf("Timeout - khong co FD nao san sang\n");
    } 
    else {
        printf("Co %d FD san sang\n", ready);
    }

    for (int i = 0; i <= maxfd; i++) {
        if (!FD_ISSET(i, &read_fds)) {
            printf("Dong FD %d\n", i);
            close(i);
        }
    }

    return 0;
}