#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("qemu_gdb_halt: started (if you see this, gdb halt was not used)\n");
    return 0;
}
