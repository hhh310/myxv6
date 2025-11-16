
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
int main(){
    char* argv[2]={"wc",0};
    int p[2];
    pipe(p);
    if(fork()==0){
        close(0);
        dup(p[0]);
        close(p[0]);
        close(p[1]);
        exec("wc",argv);
    }
    else{
        close(p[0]);
        write(p[1],"hello world\n",12);
        close(p[1]);
        wait(0);
    }
    exit(0);
}