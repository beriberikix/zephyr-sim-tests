#include <zephyr/kernel.h>
#include <zephyr/kernel_structs.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define THREAD_PRIO 5

K_THREAD_STACK_DEFINE(stack0, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack1, STACK_SIZE);

static struct k_thread thread0;
static struct k_thread thread1;

static void worker(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);
    int id = POINTER_TO_INT(p1);
    unsigned int cpu = arch_curr_cpu()->id;
    printk("qemu_smp: thread=%d cpu=%u\n", id, cpu);
}

int main(void)
{
    k_tid_t t0 = k_thread_create(&thread0, stack0, STACK_SIZE, worker,
        INT_TO_POINTER(0), NULL, NULL, THREAD_PRIO, 0, K_FOREVER);
    k_tid_t t1 = k_thread_create(&thread1, stack1, STACK_SIZE, worker,
        INT_TO_POINTER(1), NULL, NULL, THREAD_PRIO, 0, K_FOREVER);

    k_thread_cpu_mask_clear(t0);
    k_thread_cpu_mask_enable(t0, 0);
    k_thread_cpu_mask_clear(t1);
    k_thread_cpu_mask_enable(t1, 1);

    k_thread_start(t0);
    k_thread_start(t1);

    k_sleep(K_SECONDS(1));
    printk("qemu_smp: done\n");
    return 0;
}
