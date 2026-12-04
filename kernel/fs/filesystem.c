#include "types.h"
#include "param.h"
#include "fs.h"
#include "riscv.h"
#include "defs.h"
#include "config.h"

#define NINODES 200

struct fstype filesystems[] = {
#ifdef CONFIG_XVFS_FS
  {xvfs_readsb, "xvfs", XVFSMAGIC},
#endif
#ifdef CONFIG_VSFS_FS
  {vsfs_readsb, "vsfs", VSFSMAGIC},
#endif
};

// A very simple implementation of read_super:
// Just return the same superblock for all filesystems.
// For now, I plan to implement 2 filesystems -- both are same except for the name.
// struct superblock read_super(char *fsname)
// {
//   struct superblock s;

//   int nbitmap = FSSIZE / BPB + 1;
//   int ninodeblocks = NINODES / IPB + 1;
//   int nlog = LOGBLOCKS + 1; // Header followed by LOGBLOCKS data blocks.
//   int nmeta;   // Number of meta blocks (boot, sb, nlog, inode, bitmap)
//   int nblocks; // Number of data blocks

//   nmeta = 2 + nlog + ninodeblocks + nbitmap;
//   nblocks = FSSIZE - nmeta;

//   s.magic = XVFSMAGIC;
//   s.size = FSSIZE;
//   s.nblocks = nblocks;
//   s.ninodes = NINODES;
//   s.nlog = nlog;
//   s.logstart = 2;
//   s.inodestart = 2 + nlog;
//   s.bmapstart = 2 + nlog + ninodeblocks;

//   return s;

// }

// Very primitive version of strcmp
// returns 0 if the two strings are equal
static int xvstrcmp(const char *a, const char *b)
{
  while (*a && (*a == *b))
  {
      a++;
      b++;
  }
  
  // So if *a is 0 (termination char), but *b is not, this doesn't return 0
  return (*a) - (*b);
}

// TODO: Maybe we should add the magic into struct fstype, and then returns NULL if the magic doesn't match. So basically the caller should supply the magic parameter.
struct fstype *getfstype(char *fsname)
{
  // Just hardcode -- xvfs is index 0 and vsfs is index 1
  if (!fsname)
  {
    return 0;
  }

  // Loop through all filesystems, find the one matching fsname, and compare the magic
  // Right now the two filesystems are extremely similar, so comparing the magic is enough
  int i = 0;
  for (; i < sizeof(filesystems) / sizeof(filesystems[0]); i++)
  {
    if (xvstrcmp(fsname, filesystems[i].fsname) == 0)
    {
      // Eh, the superblock is not accessible from filesystem.c
      // if (sb.)
    }
  }

  // Just hardcode -- vsfs is index 0 and vsfs2 is index 1
  if (xvstrcmp(fsname, "xvfs") == 0)
  {
    return &(filesystems[0]);
  }
  else
  {
    return &(filesystems[1]);
  }
}