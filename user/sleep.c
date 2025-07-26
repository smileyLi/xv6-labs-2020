#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {

  if (argc != 2) {
    fprintf(2, "Specification for incoming parameters: 'sleep' + sleep time\n");
    exit(1);
  }//Ensure there are two parameters passed in

  int ticks = atoi(argv[1]);//Convert string type parameters to integers
  int ret = sleep(ticks);
  exit(ret);
}