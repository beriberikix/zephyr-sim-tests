#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("delayed_exit: sleeping for 60 seconds\n");
    k_sleep(K_SECONDS(60));
    printk("delayed_exit: exiting now\n");
    return 0;
}
