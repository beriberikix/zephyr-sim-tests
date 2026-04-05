#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    for (int i = 1; i <= 30; i++) {
        printk("slow_output: line %d/30\n", i);
        k_sleep(K_SECONDS(1));
    }
    printk("slow_output: done\n");
    return 0;
}
