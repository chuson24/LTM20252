#include <stdio.h>
#include <sys/select.h>

void print_binary(unsigned long x) {
    for (int i = sizeof(unsigned long) * 8 - 1; i >= 0; i--) {
        printf("%lu", (x >> i) & 1UL);
    }
    printf("\n");
}

int main() {
    fd_set fdset;
    FD_ZERO(&fdset);

    printf("Ban dau:\n");
    printf("__fds_bits[0] = %lu\n", fdset.__fds_bits[0]);
    print_binary(fdset.__fds_bits[0]);

    FD_SET(3, &fdset);
    printf("\nSau khi them socket 3:\n");
    printf("__fds_bits[0] = %lu\n", fdset.__fds_bits[0]);
    print_binary(fdset.__fds_bits[0]);

    FD_SET(4, &fdset);
    printf("\nSau khi them socket 4:\n");
    printf("__fds_bits[0] = %lu\n", fdset.__fds_bits[0]);
    print_binary(fdset.__fds_bits[0]);

    return 0;
}