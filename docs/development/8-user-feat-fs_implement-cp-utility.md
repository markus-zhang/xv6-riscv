Development notes for implementing `cp` utility

### Scope

I think it would be easier if `cp` does not accept any command line options, and only works on files and directories.

Examples:

```bash
# Copy file into the same directory
# This is doable if bleh.md exists -- yes
# This is doable if bleh.md does not exist -- yes
# This is NOT allowed if same name -- NO
cp blah.md bleh.md

# Copy file into a different directory
# This is doable if some_dir exists -- yes
# Reports error if some_dir does not exist -- yes
cp blah.md some_dir/bleh.md

# Copy file into the a directory (using the same name)
# Should check whether some_dir exists, and then chdir
# Once in some_dir, create the file and do the copy.
# 1. Need to change back to original workdir after the operation
# 2. Need to deal with nested dir such as:
#    cp blah dir1/dir2
#    For the above, we should be able to get the fd of dir2 directly, without the need of extra programming -- then use stat() 
cp blah some_dir

# TODO: Copy file from other directories to a directory
# This is not done yet
cp temp/blah some_dir
```

### Expected behaviors

1. Allow overwrite without prompt, if the file exists (this is the same as the `cp` program on Linux)

2. 

### Expected errors

1. File not found

2. Target directory not found

3. Write error (most likely not enough space)

### Some notes along the road

#### TODO:

**Why is xv6 able to fail this operation? What should be the default behavior?**

```bash
# at root
mkdir temp
cp README temp

# Copying temp to README
# failed to open dest file
```
In Linux, the behavior is to copy README into the temp directory. **Because file and directory CANNOT share the same name in *nix.**

#### How does xv6 deal with double create()?

So I'm curious about how xv6 deals with double create() -- what happens if the same file is opened in O_CREATE mode twice? For example what if I run `cp README README2` twice?

**Conclusion: each time `create()`, which is called by `sys_open()`, would find the same inode for README2, and returns it. It also resets the offset to 0, so `cp` writes from the beginning each time. The result is that README2 gets written twice with the same content.**

**Key discovery: `create()` returns the inode of existing file, too. This is coherent with the historical System V `creat()` system call, which also returns the inode of existing file given that the user has permission (See Figure 5.12, page 106 in "The Design of the UNIX Operating System")**

`sysfile.c::sys_open()` first checks whether `omode & O_CREATE`:

```C
  if (omode & O_CREATE) {
    ip = create(path, T_FILE, 0, 0);
    if (ip == 0) {
      end_op();
      return -1;
    }
  } else {
```

This is true, so it calls `sysfile.c::create()`, which calls `fs.c::namex()` to find the parent path of inode of the file (through `fs.c::nameiparent()`).

`fs.c::namex()` recursively uses `ip` and `next` to walk the directory tree to find the inode of the parent path. Eventually `fs.c::dirlookup()` manages to return a pointer to the inode, or NULL if not found.

After returning to `sysfile.c::create()`, it calls `fs.c::dirlookup()` again to look for `name`, which is the filename.

```C
  if ((ip = dirlookup(dp, name, 0)) != 0) {
    iunlockput(dp);
    ilock(ip);
    if (type == T_FILE && (ip->type == T_FILE || ip->type == T_DEVICE))
      return ip;
    iunlockput(ip);
    return 0;
  }
```

`fs.c::dirlookup()` returns 0 if not found. So if the file is already there, the code then goes into the `if` block, and reaches `return ip` because `type == T_FILE` and `ip->type == T_FILE`. And if the file is not there, `sysfile.c::create()` proceeds to allocate an inode for it (I'll omit this part because I was more interested in the first situation).

**We can now reach the conclusion that if the file already exists, create() returns its inode instead of reporting an error.**

Returning to `sysfile.c::sys_open()`, we now arrive at:

```C
  if (ip->type == T_DEVICE && (ip->major < 0 || ip->major >= NDEV)) {
    iunlockput(ip);
    end_op();
    return -1;
  }
```

Apparently it is not a device, so we skip this part and arrives at:

```C
  if ((f = filealloc()) == 0 || (fd = fdalloc(f)) < 0) {
    if (f)
      fileclose(f);
    iunlockput(ip);
    end_op();
    return -1;
  }
```

From what I see in GDB, `f` is valid, so this goes on:

```C
    f->type = FD_INODE;
    f->off = 0;
```

Note that `f->off` is reset to 0. Eventually `fd` is returned to the caller.

#### Why doesn't ls/mkdir work after cd into a child directory?

`ls` only works in the root directory. For example, if I `mkdir temp` in root, and then `ls` in root, I can see `temp` as a directory. But if I try to `cd temp` and then `ls`, it fails. However, if I `cd ..` and then `ls temp`, it works again. The same as `mkdir` that never works after a `cd`.

The reason is that `exec` needs the full path of the exeutable. So `../ls` works. Unlike proper UNIX, the shell in xv6 does not recognize user programs NOT in the cwd.