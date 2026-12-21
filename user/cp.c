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

/*
  Returns the length of filename without parent path
  e.g.
  README -> return 6
  dir1/dir2/README -> return 6 as well
  This is to help cp to ONLY append the filename of src to dest
  e.g.
  cp dir1/dir2/README dir3
  The full dest is dir3/README, not dir3/dir1/dir2/README
*/
static int
namelen(char *path)
{
  if (!path)
  {
    return 0;
  }
  int full_len = strlen(path);
  // Find the last '/'
  char *p = path + full_len - 1;
  for (; p >= path; p--)
  {
    if (*p == '/')
    {
      break;
    }
  }

  return full_len - (p - path + 1);
}

char buf[512];

int 
main(int argc, char *argv[])
{
  int debug = 0;
  char *dest = 0;
  char *src = 0;
  struct stat st;

  if (argc <= 2 || argc >= 5)
  {
    err(1, "Usage: cp [-d] <src> <dest>\n");
  }

  if (strcmp(argv[1], "-d") == 0)
  {
    if (argc == 4)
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

  /*
    Algo:
    if src is not a file
      err(src must be a file)
    
    # The only thing we need to double check is when dest is a dir
    # e.g. if temp is a dir, cp README temp fails
    # We should instead make it into cp README temp/README
    # This is consistent with cp in Linux
    if dest exists
      if dest is a directory
        copy src into dest/src
    
    # This already works for both of the cases:
    # cp README README2 -> copy file to file
    # cp README temp/README2 -> copy file to file under another dir
    # Whether dest exists has no impact to the result
    copy src into dest
    
  */

  printf("is debug: %d\n", debug);
  printf("Copying %s to %s\n", src, dest);

  int fdsrc = open(src, O_RDONLY);
  if (fdsrc < 0)
  {
    close(fdsrc);
    err(3, "failed to open src file");
  }

  if (fstat(fdsrc, &st) < 0)
  {
    close(fdsrc);
    err(3, "fstat error for source file");
  }

  if (st.type != T_FILE)
  {
    close(fdsrc);
    err(3, "cp only copies files");
  }

  // Next step, check desc, it's OK if it doesn't exist
  // But if it does exist, check whether it is a directory
  /* TODO: How do I tell between files that fail filestat() system call, and files that do not exist? -> I think this needs more code from filestat() and stat(), fstat(). I'll skip it for now.

  For example, coreutils has this code snippet:https://github.com/coreutils/coreutils/blob/17387a999c446fab250321a02cbcb7774ec6c032/src/cp.c#L299C1-L305C3

  So apparently lstat can tell the caller function what kind of error it detects. We don't have this luxury, and I don't want to change the system call yet, so let's live with it.

  if (lstat (dest, &sb))
    {
      if (errno != ENOENT)
      {
        error (0, errno, "%s", dest);
        return 1;
      }
  */
  // filestat() returns -1 if something is wrong, and 0 if runs successfully
  int dest_len = strlen(dest);
  // Strip of the parent path, just the filename. This is to make sure that when we concatenate the two names like
  int src_len = namelen(src);

  // cp README mydir, where mydir is a directory
  // extra '/' and '\0'
  // I moved the malloc here from inside of the if statement because it is easier to free() it
  char *true_dest = malloc(dest_len + src_len + 2);
  if (stat(dest, &st) == 0)
  {
    // file exist, if it is a folder we need to append the filename
    // e.g. cp README mydir (assuming mydir is a directory)
    // this should be: cp README mydir/README (and will overwrite if it's already there)
    printf("stat: %d\n", st.type);
    if (st.type == T_DIR)
    {
      // concatenate into dest/src
      // NOTE: No need to check whether desc has a '/' at the end (e.g. cp README mydir/),
      // because skipelem() skips '/' -> multiple '/'s is OK
      printf("dest is a directory\n");
      // For dest such as dir1/dir2/README, we cannot use the full string, use README instead
      // strlen(dest) - dest_len = 0 for paths that do not have parent directories, such as README,
      // but for dir1/dir2/README, it moves the pointer to point to 'R'
      memmove(true_dest, dest + (strlen(dest) - dest_len), dest_len);
      true_dest[dest_len] = '/';
      memmove(true_dest + dest_len + 1, src, src_len);
      true_dest[dest_len + src_len + 1] = '\0';
    }
  }
  else
  {
    // For all other situations, just copy dest into true_dest
    // cp README README2
    // cp README mydir/README2
    // Both are fine with the original dest because xv6 filesystem is able to find files in other directories
    memmove(true_dest, dest, dest_len);
    true_dest[dest_len] = '\0';
  }

  //debug
  printf("dest: %s\n", true_dest);

  // sys_open() calls create(),
  // if the file already exists, create() returns its inode instead of reporting an error, by UNIX' convention (e.g. System V).
  int fddest = open(true_dest, O_CREATE | O_WRONLY);
  if (fddest < 0)
  {
    close(fdsrc);
    close(fddest);
    free(true_dest);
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
      free(true_dest);
      err(5, "failed to write destination file");
    }
  }

  close(fdsrc);
  close(fddest);
  free(true_dest);

  exit(0);
}