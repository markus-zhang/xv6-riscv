1. ~~Create a new subdirectory `fs` under `kernel` and figure out how to modify `Makefile` to compile something in that subdirectory too.~~

2. ~~Maybe optimize the directory structure first -- create an `include/` directory and move all kernel header files there. Ignore the user header files for now.~~

2026-11-29

I decide to remove all texts in this file and start from scratch. Each TODO should be a coding item, not a reading/research item. I don't have any experience to design, so reading/research should lead to coding.

[X] TODO: Modify `mkfs_vfs.c` so that the program should take the -o and -f options.

  E.g.: `-o fs.img -f xvfs <List of user space programs>` 
  
  Output to `fs.img`, using the XVFS filesystem -> `mkfs_vfs.c` should call `mkfs_xvfs()` to setup xvfs specific stuffs. 

  This also means I should create two `params.h`, one for xvfs and one for vsfs, and `mkfs_vfs.c` should include one of them based on the `-f` option.

[ ] TODO: Introduce VFS to the kernel and see if it compiles.

[ ] TODO: Buffer cache is inherent to ALL filesystems in xv6. Find a way to implement a buffer cache system for a specific filesystem (check Linux 1.00 filesystem code -- I recall some filesystems have their own buffer cache code)