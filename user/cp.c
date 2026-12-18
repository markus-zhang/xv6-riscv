#include "param.h"
#include "types.h"
#include "fcntl.h"
#include "stat.h"
#include "user/user.h"

struct cp_error
{
  int error_no;
  char *error_message;
};

static void
err(int err_no, char *message)
{
  printf("%s\n", message);
  exit(err_no);
}

char buf[512];

int 
main(int argc, char *argv[])
{
  int debug = 0;
  char *dest = 0;
  char *src = 0;

  // struct cp_error err[] = {
  //   {1, "Incorrect number of command line arguments"},
  // };

  if (argc <= 2 || argc >= 5)
  {
    err(1, "Usage: cp [-d] <src> <dest>\n");
  }

  if (argc == 4)
  {
    if (strcmp(argv[1], "-d") == 0)
    {
      debug = 1;
    }
    else
    {
      err(1, "Usage: cp [-d] <source> <dest>\n");
    }
  }

  // argc[last] = dest
  // argc[last - 1] = src
  dest = argv[argc - 1];
  src = argv[argc - 2];

  // Debugging starts
  // struct stat st;
  // if (stat(dest, &st) < 0)
  // {
  //   printf("fstat error for %s\n", dest);
  //   exit(1);
  // }
  // printf("dest type: %d\n", st.type);
  // exit(0);
  // Debugging ends

  printf("debug: %d\n", debug);
  printf("Copying %s to %s\n", dest, src);

  // Next step, print the first 512 bytes of the source file
  int fdsrc = open(src, O_RDONLY);
  if (fdsrc < 0)
  {
    close(fdsrc);
    err(3, "failed to open src file");
  }

  // sys_open() calls create(),
  // if the file already exists, create() returns its inode instead of reporting an error, by UNIX' convention (e.g. System V).
  int fddest = open(dest, O_CREATE | O_WRONLY);
  if (fddest < 0)
  {
    close(fdsrc);
    close(fddest);
    err(4, "failed to open dest file");
  }

  int fsrc = 0;
  int total = 0;

  while ((fsrc = read(fdsrc, buf, sizeof(buf))) > 0)
  {
    total += fsrc;
    printf("%d of total bytes read\n", total);
    if (write(fddest, buf, fsrc) < 0)
    {
      close(fdsrc);
      close(fddest);
      err(5, "failed to write destination file");
    }
  }

  close(fdsrc);
  close(fddest);

  exit(0);
}