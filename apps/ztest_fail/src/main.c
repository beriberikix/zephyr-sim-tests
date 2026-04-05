#include <zephyr/ztest.h>

ZTEST_SUITE(ztest_fail_suite, NULL, NULL, NULL, NULL, NULL);

ZTEST(ztest_fail_suite, test_passes)
{
    zassert_true(true, "Expected true");
}

ZTEST(ztest_fail_suite, test_forced_failure)
{
    zassert_true(false, "Intentional failure for orchestrator validation");
}

void test_main(void)
{
    ztest_run_all(NULL, false, 1, 1);
}
