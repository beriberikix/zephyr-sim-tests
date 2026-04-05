#include <zephyr/kernel.h>
#include <zephyr/random/random.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    uint32_t v1 = sys_rand32_get();
    uint32_t v2 = sys_rand32_get();
    uint32_t v3 = sys_rand32_get();

    printk("seed_rng: v1=%u v2=%u v3=%u\n", v1, v2, v3);
    return 0;
}
