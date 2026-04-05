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

static int get_port(void)
{
    int port = 4242;

#ifdef CONFIG_ARCH_POSIX
    int argc = 0;
    char **argv = NULL;
    native_get_test_cmd_line_args(&argc, &argv);
    if (argc > 0) {
        int parsed = atoi(argv[0]);
        if (parsed > 0 && parsed <= 65535) {
            port = parsed;
        }
    }
#endif

    return port;
}

int main(void)
{
    int port = get_port();
    int server_fd = -1;
    int client_fd = -1;
    struct sockaddr_in addr;
    char buf[256];

    printk("tcp_echo_server: starting on port %d\n", port);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        printk("tcp_echo_server: socket failed errno=%d\n", errno);
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((uint16_t)port);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printk("tcp_echo_server: bind failed errno=%d\n", errno);
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 1) < 0) {
        printk("tcp_echo_server: listen failed errno=%d\n", errno);
        close(server_fd);
        return 1;
    }

    printk("tcp_echo_server: listening\n");
    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        printk("tcp_echo_server: accept failed errno=%d\n", errno);
        close(server_fd);
        return 1;
    }

    int n = recv(client_fd, buf, sizeof(buf), 0);
    if (n > 0) {
        send(client_fd, buf, (size_t)n, 0);
        printk("tcp_echo_server: echoed %d bytes\n", n);
    }

    close(client_fd);
    close(server_fd);
    printk("tcp_echo_server: exiting\n");
    return 0;
}
