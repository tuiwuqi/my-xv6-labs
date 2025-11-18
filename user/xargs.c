#include "kernel/types.h"
#include "user/user.h"
#include "kernel/param.h"

#define MSGSIZE 16
//echo hello too | xargs echo bye
int main(int argc ,char*argv[]){
    //get stdout by reading stdin
    sleep(10);
    char buf[MSGSIZE];
    read(0,buf,MSGSIZE);
    //printf("std output: %s\n",buf);

    //get xargs params
    char * xargv[MAXARG];
    int xargc = 0;
    for(int i=1;i<argc;i++){
        xargv[xargc] = argv[i];
        xargc++;
    }

    //printf("xargv[0]:%s, xargc:%d\n",xargv[0],xargc);

    char*p = buf;
    for(int i =0;i<MSGSIZE;i++){
        if(buf[i]=='\n'){
            int pid = fork();
            if(pid>0){
                p = &buf[i+1];
                wait(0);
            }else{
                buf[i]=0;
                xargv[xargc] = p;
                xargc++;
                xargv[xargc] = 0;
                xargc++;
                //printf("xargv[0]:%s, xargc:%d\n",xargv[0],xargc);
                exec(xargv[0],xargv);
                exit(1);
            }
        }
    }
    // for(int i=0;i<argc;i++){
    //     printf("argv[%d]:%s\n",i,argv[i]);
    // }
    //use exec
    exit(0);
}