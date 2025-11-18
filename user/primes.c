#include "kernel/types.h"
#include "user/user.h"
void process(int pd[]) ;

void process(int pd[]) {
    int num;

    // read first number -> this process' prime
    if (read(pd[0], &num, sizeof(num)) <= 0) {
        close(pd[0]);
        exit(0);
    }
    int prime = num;
    printf("prime %d\n", prime);

    // create pipe for right neighbor
    int right_pd[2];
    if (pipe(right_pd) < 0) {
        printf("pipe failed\n");
        close(pd[0]);
        exit(1);
    }

    int pid = fork();
    if (pid < 0) {
        printf("fork failed\n");
        close(pd[0]);
        close(right_pd[0]);
        close(right_pd[1]);
        exit(1);
    }

    if (pid == 0) {
        // CHILD: becomes next filter, READ from right_pd[0]
        close(right_pd[1]); // child won't write
        close(pd[0]);       // child doesn't need left pipe read end
        process(right_pd);
        // process(...) should not return, defensive cleanup:
        close(right_pd[0]);
        exit(0);
    } else {
        // PARENT: filter and WRITE to right_pd[1]
        close(right_pd[0]); // parent won't read right pipe

        while (read(pd[0], &num, sizeof(num)) > 0) {
            if (num % prime != 0) {
                if (write(right_pd[1], &num, sizeof(num)) != sizeof(num)) {
                    // write error, break
                    break;
                }
            }
        }

        // finished sending numbers -> close and wait
        close(pd[0]);
        close(right_pd[1]);
        wait(0);
        exit(0);
    }
}


int main(int argc, char*argv[])
{   
    int pd[2];
    pipe(pd);

    int pid = fork();
    if (pid < 0)
    {
        printf("fork failed");
        exit(1);
    }else if (pid==0)
    {
        close(pd[1]);
        process(pd);
        close(pd[0]);
        exit(0);
    }else{
        close(pd[0]);
        //parents process
        for(int count=2;count<=35;count++)
        {
            write(pd[1],&count,sizeof(int));
        }
        close(pd[1]);
        wait(0);
        exit(0);
    }
    exit(0);
}