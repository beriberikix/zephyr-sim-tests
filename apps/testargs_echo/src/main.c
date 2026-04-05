#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#ifdef CONFIG_ARCH_POSIX
#include "cmdline.h"
#endif

int main(void)
{
#ifdef CONFIG_ARCH_POSIX
    int argc = 0;
    char **argv = NULL;

    native_get_test_cmd_line_args(&argc, &argv);
    printk("testargs_echo: argc=%d\n", argc);

    for (int i = 0; i < argc; i++) {
        printk("testargs_echo: argv[%d]=%s\n", i, argv[i]);
    }
#else
    printk("testargs_echo: not running on native_sim (no testargs API)\n");
#endif

    return 0;
}
