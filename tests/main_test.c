#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include "pen_handler.h"

void test_double_touch(void)
{
    CU_ASSERT(read_input("tests/double_tap.bin") == 1);
}

void test_single_touch(void){
    CU_ASSERT(read_input("tests/single_tap.bin") == 0);
}

void test_swipe(void){
    CU_ASSERT(read_input("tests/swipe.bin") == 0);
}

int main()
{
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("Test number of touch", 0, 0);
    CU_add_test(suite, "test of double touch", test_double_touch);
    CU_add_test(suite, "test of single touch", test_single_touch);
    CU_add_test(suite, "test of swpie", test_swipe);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}