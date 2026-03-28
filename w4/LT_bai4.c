#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    pid_t pid = fork();

    if(pid == 0){
        printf("Tiến trình con kết thúc\n");
        _exit (0);
    }else{
        sleep(10);
        printf("Tiến trình cha dang ngu\n");
    }
    return 0;

}