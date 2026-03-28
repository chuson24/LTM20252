#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {

    pid_t pid = fork();
    pid_t ppid = fork();

    printf("PID cua tien trinh hien tai: %d\n", getpid());
    printf("PID cua tien trinh cha: %d\n", getppid());

    return 0;
}