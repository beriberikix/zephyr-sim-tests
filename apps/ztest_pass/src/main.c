#include <zephyr/ztest.h>

ZTEST_SUITE(ztest_pass_suite, NULL, NULL, NULL, NULL, NULL);

ZTEST(ztest_pass_suite, test_true)
{
    zassert_true(true, "Expected true");
}

ZTEST(ztest_pass_suite, test_equal)
{
    zassert_equal(2 + 2, 4, "Math broke");
}

ZTEST(ztest_pass_suite, test_not_null)
{
    const char *msg = "ok";
    zassert_not_null(msg, "Expected non-null pointer");
}

void test_main(void)
{
    ztest_run_all(NULL, false, 1, 1);
}
