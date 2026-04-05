#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("qemu_basic: Hello from QEMU!\n");
    return 0;
}
