#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main() {
    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    // Gán địa chỉ IP 192.168.1.1
    if (inet_pton(AF_INET, "192.168.1.1", &addr.sin_addr) <= 0) {
        printf("Dia chi IP khong hop le!\n");
        return 1;
    }

    printf("Khoi tao sockaddr_in thanh cong!\n");
    printf("sin_family = %d\n", addr.sin_family);
    printf("sin_port = %d\n", ntohs(addr.sin_port));
    printf("sin_addr = %s\n", "192.168.1.1");

    return 0;
}