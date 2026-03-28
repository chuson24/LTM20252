#include <stdio.h>
#include <poll.h>
#include <unistd.h>

int main() {
    struct pollfd fds[1];

    fds[0].fd = 0;
    fds[0].events = POLLIN;

    int ret = poll(fds, 1, -1);

    if (ret > 0) {
        if (fds[0].revents & POLLIN) {
            char buf[100];
            int n = read(0, buf, sizeof(buf) - 1);
            if (n > 0) {
                buf[n] = '\0';
                printf("%s", buf);
            }
        }
    }

    return 0;
}