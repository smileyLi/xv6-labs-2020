#include "kernel/types.h"
#include "user/user.h"

void pass(int passpipe)
{
    int pipes[2];
    int mynum = 0, passnum = 0, iffork = 0;

    while(1){
        int t = read(passpipe, &passnum, sizeof(passnum));

        //When this process has read all the data from the previous pipe
        if(t == 0){
            close(passpipe);
            if(iffork){
                close(pipes[1]);
                wait(0);
            }
            exit(0);
        }

        if(mynum == 0){
            mynum = passnum;
            printf("prime %d\n", mynum);
        }

        if(passnum % mynum != 0){
            if(!iffork){
                iffork = 1;
                pipe(pipes);
                int f = fork();
                //Parent process
                if(f > 0){
                    close(pipes[0]);
                }

                //Child process
                else if (f == 0){
                    close(pipes[1]);
                    close(passpipe);
                    pass(pipes[0]);
                }
            }

            write(pipes[1], &passnum, sizeof(passnum));
        }
    }
}

int main(int argc, char* argv[])
{
    int pipes[2];
    pipe(pipes);

    for(int i = 2; i <= 35; i++){
        write(pipes[1], &i, sizeof(i));
    }//Input all initial data into the pipe

    close(pipes[1]);
    pass(pipes[0]);
    exit(0);
}