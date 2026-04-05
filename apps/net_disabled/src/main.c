#include <errno.h>

#include <zephyr/kernel.h>
#include <zephyr/posix/sys/socket.h>
#include <zephyr/posix/unistd.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        printk("net_disabled: socket failed errno=%d\n", errno);
    } else {
        printk("net_disabled: socket created fd=%d\n", fd);
        close(fd);
    }

    return 0;
}
