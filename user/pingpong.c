#include "kernel/types.h"
#include "user/user.h"
int main(){
    int p1[2];   //parents->children
    int p2[2];   // children ->parents
    pipe(p1);
    pipe(p2);
    char buff[10];
    if(fork()==0){
        close(p1[1]);
        close(p2[0]);
        read(p1[0],buff,sizeof(buff));
        printf("%d: received %s\n",getpid(),buff);
        write(p2[1],"pong",4);
        exit(0);
    }
    else{
        close(p1[0]);
        close(p2[1]);
        write(p1[1],"ping",4);
        read(p2[0],buff,sizeof(buff));
        printf("%d: received %s\n",getpid(),buff);
        wait(0);
        exit(0);
    }
}