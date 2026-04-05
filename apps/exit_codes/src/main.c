#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#ifdef CONFIG_ARCH_POSIX
#include "nsi_main.h"
#endif

int main(void)
{
    printk("exit_codes: forcing exit code 1\n");

#ifdef CONFIG_ARCH_POSIX
    nsi_exit(1);
    while (1) {
        k_sleep(K_SECONDS(1));
    }
#else
    return 1;
#endif
}
