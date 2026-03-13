#include <stdio.h>
#include <arpa/inet.h>
#include <string.h>

int main() {
    char ip_str[INET_ADDRSTRLEN];   // lưu IP nhập vào
    char ip_out[INET_ADDRSTRLEN];   // lưu IP sau khi chuyển lại
    struct in_addr addr;            // lưu IP dạng nhị phân

    printf("Nhap dia chi IP: ");
    scanf("%s", ip_str);

    // chuyển từ chuỗi sang dạng nhị phân
    if (inet_pton(AF_INET, ip_str, &addr) != 1) {
        printf("Dia chi IP khong hop le!\n");
        return 1;
    }

    printf("Chuyen sang dang nhi phan thanh cong.\n");

    // chuyển lại từ nhị phân sang chuỗi
    if (inet_ntop(AF_INET, &addr, ip_out, sizeof(ip_out)) == NULL) {
        printf("Loi khi chuyen nguoc lai!\n");
        return 1;
    }

    unsigned int ip = ntohl(addr.s_addr);

    printf("IP dang nhi phan: ");

    for(int i = 31; i >= 0; i--) {
        printf("%d", (ip >> i) & 1);

        if(i % 8 == 0 && i != 0)
            printf(".");
    }

    printf("\n");

    printf("Dia chi IP sau khi chuyen lai: %s\n", ip_out);
    return 0;
}