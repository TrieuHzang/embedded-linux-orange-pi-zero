#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd;
    const char msg[] = "Hello from User Space!";
    char buffer[9];
    ssize_t n;

    fd = open("/dev/hello", O_RDWR);

    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    printf("File Descriptor: %d\n", fd);

    n = write(fd, msg, sizeof(msg) - 1);

    if (n != sizeof(msg) - 1)
    {
        if (n < 0)
            perror("write");
        else
            fprintf(stderr, "Incomplete write\n");

        close(fd);
        return 1;
    }

    printf("Written: %zd bytes\n", n);

    while ((n = read(fd, buffer, sizeof(buffer) - 1)) > 0)
    {
        buffer[n] = '\0';

        printf("Read %zd bytes: \"%s\"\n", n, buffer);
    }

    if (n < 0)
    {
        perror("read");
        close(fd);
        return 1;
    }

    printf("EOF reached\n");

    close(fd);

    return 0;
}
