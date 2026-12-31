#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "hello_ioctl.h"

int main(void)
{
    int fd;
    __u32 level = 75;
    __u32 length = 0;

    fd = open("/dev/hello", O_RDWR);

    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    if (ioctl(fd, HELLO_SET_LEVEL, &level) < 0)
        goto error;

    level = 0;

    if (ioctl(fd, HELLO_GET_LEVEL, &level) < 0)
        goto error;

    printf("Current level: %u\n", (unsigned int)level);

    if (ioctl(fd, HELLO_GET_LEN, &length) < 0)
        goto error;

    printf("Buffer length: %u\n", (unsigned int)length);

    if (ioctl(fd, HELLO_CLEAR, 0) < 0)
        goto error;

    if (ioctl(fd, HELLO_GET_LEN, &length) < 0)
        goto error;

    printf("After clear: %u bytes\n", (unsigned int)length);

    close(fd);

    return 0;

error:
    perror("ioctl");
    close(fd);
    return 1;
}
