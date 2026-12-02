// Similar to autoconf.h in Linux 1.00
// For now, config.h only defines which filesystems should be available in struct fstype filesystems[] in filesystem.c

/*
  Filesystems
*/

#define CONFIG_XVFS_FS 1
#define CONFIG_VSFS_FS 1
#undef  CONFIG_MINIX_FS