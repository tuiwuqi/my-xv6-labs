#include "kernel/types.h"
#include "user/user.h"
int main(int argc,char*argv[])
{
    int status;
    int pipefd[2];
    pipe(pipefd);
    int pid = fork();
    char *send_byte[2] = {"ping","pong"};
    char recv_byte0[10];
    char recv_byte1[10];
    if (pid<0)
    {
        printf("fork failed");
    }
    
    if (pid == 0)
    {
        //sleep(5);
        read(pipefd[0],recv_byte0,10);
        printf("%d: received %s\n",getpid(),recv_byte0);
        write(pipefd[1],send_byte[1],strlen(send_byte[1]));
        
        close(pipefd[0]);
        close(pipefd[1]);
    }
    else
    {
        write(pipefd[1],send_byte[0],strlen(send_byte[0]));
        wait(&status);
        read(pipefd[0],recv_byte1,10);
        printf("%d: received %s\n",getpid(),recv_byte1);

        close(pipefd[0]);
        close(pipefd[1]);
    }
    exit(0);
}