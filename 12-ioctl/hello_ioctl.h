#ifndef HELLO_IOCTL_H
#define HELLO_IOCTL_H

#include <linux/ioctl.h>
#include <linux/types.h>

#define HELLO_MAGIC 'H'

#define HELLO_GET_LEN   _IOR(HELLO_MAGIC, 1, __u32)
#define HELLO_CLEAR     _IO(HELLO_MAGIC, 2)
#define HELLO_SET_LEVEL _IOW(HELLO_MAGIC, 3, __u32)
#define HELLO_GET_LEVEL _IOR(HELLO_MAGIC, 4, __u32)

#endif
