#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("rtc_check: uptime_ms_at_boot=%lld\n", k_uptime_get());
    return 0;
}
