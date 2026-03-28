#include <stdio.h>
#include <sys/select.h>

int main() {
    fd_set read_fds;

    int listener = 3; 
    int client   = 4; 

    int maxfd = (listener > client) ? listener : client;

    FD_ZERO(&read_fds);
    FD_SET(listener, &read_fds);
    FD_SET(client, &read_fds);

    int ret = select(maxfd + 1, &read_fds, NULL, NULL, NULL);

    if (ret < 0) {
        perror("select loi");
        return 1;
    }

    if (FD_ISSET(listener, &read_fds)) {
        printf("Listener san sang: co client moi ket noi\n");
    }

    if (FD_ISSET(client, &read_fds)) {
        printf("Client san sang: co du lieu gui den\n");
    }

    return 0;
}