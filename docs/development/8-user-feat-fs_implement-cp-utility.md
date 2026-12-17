Development notes for implementing `cp` utility

### Scope

I think it would be easier if `cp` does not accept any command line options, and only works on files and directories.

Examples:

```bash
# Copy file into the same directory
cp blah.md bleh.md

# Copy file into a different directory
cp blah.md newdir/bleh.md

# Copy directories into the same (parent) directory
cp blah bleh
```

### Expected behaviors

1. Allow overwrite without prompt, if the file exists (this is the same as the `cp` program on Linux)

2. 

### Expected errors

1. File not found

2. Target directory not found

3. Write error (most likely not enough space)

### Some notes along the road

So I'm curious about how xv6 deals with double create() -- what happens if the same file is opened in O_CREATE mode twice?

`sysfile.c::create()` calls `fs.c::namex()` to find the parent path of inode of the file (through `fs.c::nameiparent()`).

`fs.c::namex()` recursively uses `ip` and `next` to walk the directory tree to find the inode of the parent path. Eventually `fs.c::dirlookup()` manages to return a pointer to the inode, or NULL if not found.

Then it calls `fs.c::dirlookup()` again to look for `name`, which is the filename. `fs.c::dirlookup()` returns 0 if not found. **So if the file is already there, the code then goes into `if ((ip = dirlookup(dp, name, 0)) != 0) {}` block