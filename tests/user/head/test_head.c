#include "param.h"
#include "types.h"
#include "fcntl.h"
#include "stat.h"
#include "user/user.h"

int main(int argc, char *argv)
{
  int pid = fork();
  if (pid == 0)
  {
    char *args[2] = {"head", "README"};
    exec("head", args);
    exit(1);
  }
  else if (pid < 0)
  {
    fprintf(1, "test_head: fork failed\n");
    exit(2);
  }

  int st = 0;
  wait(&st);

  return 0;
}