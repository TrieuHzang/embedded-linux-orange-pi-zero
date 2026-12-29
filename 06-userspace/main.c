#include <unistd.h>
#include <stdio.h>

int main(void)
{
    const char msg[] = "Hello from Orange Pi!\n";

    write(STDOUT_FILENO, msg, sizeof(msg) - 1);

    printf("My PID: %ld\n", (long)getpid());

    return 0;
}
