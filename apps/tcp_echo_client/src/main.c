#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include <zephyr/kernel.h>
#include <zephyr/net/socket.h>
#include <zephyr/sys/printk.h>
#include <unistd.h>

#ifdef CONFIG_ARCH_POSIX
#include "cmdline.h"
#endif

static void get_target(const char **host, int *port)
{
    *host = "127.0.0.1";
    *port = 4242;

#ifdef CONFIG_ARCH_POSIX
    int argc = 0;
    char **argv = NULL;
    native_get_test_cmd_line_args(&argc, &argv);
    if (argc > 0) {
        *host = argv[0];
    }
    if (argc > 1) {
        int parsed = atoi(argv[1]);
        if (parsed > 0 && parsed <= 65535) {
            *port = parsed;
        }
    }
#endif
}

int main(void)
{
    const char *host;
    int port;
    get_target(&host, &port);

    int fd = -1;
    struct sockaddr_in addr;
    char buf[256];
    const char *probe = "ping";

    printk("tcp_echo_client: connecting to %s:%d\n", host, port);

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        printk("tcp_echo_client: socket failed errno=%d\n", errno);
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);

    /* Simple dotted-decimal parse via inet_pton-like manual conversion.
     * Zephyr native_sim supports inet_pton but availability varies by config,
     * so we use zsock_inet_pton when available. */
    if (zsock_inet_pton(AF_INET, host, &addr.sin_addr) <= 0) {
        printk("tcp_echo_client: bad address %s\n", host);
        close(fd);
        return 1;
    }

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printk("tcp_echo_client: connect failed errno=%d\n", errno);
        close(fd);
        return 1;
    }

    int sent = send(fd, probe, strlen(probe), 0);
    if (sent <= 0) {
        printk("tcp_echo_client: send failed errno=%d\n", errno);
        close(fd);
        return 1;
    }

    int n = recv(fd, buf, sizeof(buf), 0);
    if (n > 0) {
        printk("tcp_echo_client: ok echoed %d bytes\n", n);
    } else {
        printk("tcp_echo_client: fail recv=%d errno=%d\n", n, errno);
        close(fd);
        return 1;
    }

    close(fd);
    printk("tcp_echo_client: done\n");
    return 0;
}
