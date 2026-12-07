1. ~~Create a new subdirectory `fs` under `kernel` and figure out how to modify `Makefile` to compile something in that subdirectory too.~~

2. ~~Maybe optimize the directory structure first -- create an `include/` directory and move all kernel header files there. Ignore the user header files for now.~~

2026-11-29

I decide to remove all texts in this file and start from scratch. Each TODO should be a coding item, not a reading/research item. I don't have any experience to design, so reading/research should lead to coding.

[X] TODO: Modify `mkfs_vfs.c` so that the program should take the -o and -f options.

  E.g.: `-o fs.img -f xvfs <List of user space programs>` 
  
  Output to `fs.img`, using the XVFS filesystem -> `mkfs_vfs.c` should call `mkfs_xvfs()` to setup xvfs specific stuffs. 

  This also means I should create two `params.h`, one for xvfs and one for vsfs, and `mkfs_vfs.c` should include one of them based on the `-f` option.

[ ] TODO: Introduce VFS to the kernel and see if it compiles.

[ ] TODO: Use mkfs_vfs to make a vsfs image and see if it works in xv6. The only difference is the MAGIC and the size of 3,000 blocks instead of 2,000 blocks, so it should work without issue.

[ ] TODO: Buffer cache is inherent to ALL filesystems in xv6. Find a way to implement a buffer cache system for a specific filesystem (check Linux 1.00 filesystem code -- I recall some filesystems have their own buffer cache code)

[ ] TODO: Small Object Kernel Allocator -- I have thought about this today when I'm riding the train. I've jot down a few bullet points:

- The pain point is that I cannot dynamically allocate objects in the kernel space. For example, I cannot allocate `struct super_block` and get a pointer from an allocator, UNLESS I'm allocating a whole page of 4KB for it. This doesn't make a lot of sense.

- To make it as simple and intuitive as possible, the design is very straightfoward: The SOKA only asks for one page of 4KB of memory from `kalloc()`. The region contains the following parts:

  - Header block: A 32-byte bitmap block -> 256 bits, each for one 16-byte small object block ("small block") -> The first two bits are always 1 because the first two 16-byte blocks are occupied by the header block itself;

  - Small object blocks: 254 16-byte small blocks;

- The SOKA only takes care of initialization, allocation and free. 

  - `small_alloc()` linearly search the bitmap, find a free one and returns the index of the corresponding array element. For example, assuming small block 0, 1, 2 and 3 are already occupied, next allocation returns 4. If it cannot find a free block, it returns -1. 
  
  - `small_free()` (as well as initialization) writes dirty data (such as `0x7777777777777777`) into the block.

  - SOKA does NOT know when it should free the block. The subsystem that owns the small block should call `small_free()` once it no longer needs it. Wrapping up the pointer with a ref count could be a good idea -- the subsystem calls `small_free()` whenever the ref count goes to 0. It is possible to use an internal ref counter (ref counter embedded in the small object) if the object is small enough, as the ref counter is an integer that takes 4 bytes.

  - The ^ design is obviously better than asking SOKA to manage the ref counter. First, since ref counter takes space too, this guarantees that all 16 bytes can be used by guest subsystems; Second, SOKA does not need to know the other subsystems; Third, not all guest subsystems need to use ref count, if it doesn't care -- e.g. if a subsystem knows that it itself is the sole user of the small objects it owns, and it is only owning a handful of small objects, the subsystem can simply leave the free towards the very end -- when the kernel frees the whole small object page.

- The SOKA data structure should be protected by a spin lock.I'm not good at locking so I need to read xv6 source code and figure out when to lock and unlock.