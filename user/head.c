#include "param.h"
#include "types.h"
#include "fcntl.h"
#include "stat.h"
#include "user/user.h"

// OK this is some repetition, should put this into a small library...
static void
err(int err_no, char *message)
{
  printf("%s\n", message);
  exit(err_no);
}

// Just a straight copy...should have a string library though
static void
putchar(int fd, char c)
{
  write(fd, &c, 1);
}

int 
main(int argc, char *argv[])
{
  int debug = 1;
  // default: print out 5 lines, maybe?
  int number = 5;
  char *filename = 0;
  struct stat st;
  char buf[64];

  if (argc != 2 && argc != 4)
  {
    err(1, "Usage: head [-n <number>] <file>\n");
  }

  if (strcmp(argv[1], "-n") == 0)
  {
    number = atoi(argv[2]);
  }

  filename = argv[argc - 1];

  printf("is debug: %d\n", debug);
  printf("Printing the first %d lines of %s to console\n", number, filename);

  int fd = open(filename, O_RDONLY);
  if (fd < 0)
  {
    close(fd);
    err(2, "failed to open file");
  }

  if (fstat(fd, &st) < 0)
  {
    close(fd);
    err(3, "fstat error for file");
  }

  if (st.type != T_FILE)
  {
    close(fd);
    err(4, "head only opens files");
  }

  int bytesread = 0;
  // TODO: Does fileread() automatically clears buf everytime?
  while ((bytesread = read(fd, buf, sizeof(buf))) > 0)
  {
    // printf("%d of bytes read\n", bytesread);

    // print each char
    // if there is leftover in buf, it's OK. The next buf continues to print.
    for (int i = 0; i < bytesread; i++)
    {
      char c = buf[i];
      putchar(1, c);
      if (c == '\n')
      {
        number -= 1;
        if (number <= 0)
        {
          return 0;
        }
      }
    }

  }

  return 0;
}