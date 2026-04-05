#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    int64_t start = k_uptime_get();
    printk("rt_timing: start_uptime_ms=%lld\n", start);

    for (int i = 0; i < 5; i++) {
        k_sleep(K_SECONDS(1));
        printk("rt_timing: tick=%d uptime_ms=%lld\n", i + 1, k_uptime_get());
    }

    int64_t end = k_uptime_get();
    printk("rt_timing: end_uptime_ms=%lld delta_ms=%lld\n", end, end - start);
    return 0;
}
