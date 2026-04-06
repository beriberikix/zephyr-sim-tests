#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#include <zephyr/sys/printk.h>

static int cmd_ping(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(sh, "pong");
    return 0;
}

SHELL_CMD_REGISTER(ping, NULL, "Reply with pong", cmd_ping);

int main(void)
{
    printk("shell_basic: ready (try: help, kernel version, ping)\n");

    while (1) {
        k_sleep(K_SECONDS(1));
    }

    return 0;
}
