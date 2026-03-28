#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>


int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // Tiến trình con
        printf("Day la tien trinh con, PID = %d\n", getpid());
    } else if (pid > 0) {
        // Tiến trình cha
        printf("Day la tien trinh cha, PID = %d, PID con = %d\n", getpid(), pid);
    } else {
        // fork loi
        perror("fork that bai");
    }

    return 0;
}