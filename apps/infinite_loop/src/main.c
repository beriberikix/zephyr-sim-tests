#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("infinite_loop: entering endless loop\n");
    while (1) {
        k_sleep(K_MSEC(100));
    }
}
