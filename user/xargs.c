#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "user/user.h"

#define buf_size 512

int main(int argc, char* argv[])
{
    if(argc < 2){
        fprintf(2, "Specification for incoming parameters: 'xargs' + added parameters\n");
        exit(1);
    }

    char buf[buf_size] = { 0 };
    int s = read(0, buf, buf_size);

    if(s < 0){
        exit(1);
    }
    else if(s == 0){
        argv[argc] = 0;
        exec(argv[1], argv + 1);
    }

    char *newargv[MAXARG];
    int newargc = 0;
    for(int i = 1; i < argc; i++){
        newargv[newargc] = argv[i];
        newargc++;
    }

    char *p = buf;
    for(int i = 0; i < s; i++){
        if(buf[i] == '\n' || buf[i] == 0){
            int f = fork();
            if(f > 0){
                wait(0);
                p = &buf[i + 1];
            }
            else if(f == 0){
                buf[i] = 0;
                newargv[newargc] = p;
                newargc++;
                newargv[newargc] =0;
                newargc++;

                exec(newargv[0], newargv);
                exit(1);
            }
        }
    }

    wait(0);
    exit(0);
}