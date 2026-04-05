#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("hello_world: Hello World!\n");
    return 0;
}
