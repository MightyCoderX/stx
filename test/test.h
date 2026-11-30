#ifndef _TEST_H
#define _TEST_H

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"

#define STR(tok) #tok

static int test_fail_count = 0;

#define FAIL(fmt, ...)                                   \
    do                                                   \
    {                                                    \
        test_fail_count++;                               \
        fprintf(stderr, RED "[FAIL] %s " fmt RESET "\n", \
            __func__, ##__VA_ARGS__);                    \
    } while (0)

#define PASS(fmt, ...) \
    fprintf(stderr, GREEN "[PASS] %s " fmt RESET "\n", __func__, ##__VA_ARGS__)

#define WARN(fmt, ...)                                                      \
    fprintf(stderr, YELLOW "[Warn] %s " fmt RESET, __func__, ##__VA_ARGS__)

#define TODO(fmt, ...)                                                        \
    fprintf(stderr, BLUE "TODO: (in %s) " fmt RESET, __func__, ##__VA_ARGS__)

#define TEST(name, condition)                        \
    do                                               \
    {                                                \
        if (condition)                               \
            PASS("| (%s) %s", name, STR(condition)); \
        else                                         \
            FAIL("| (%s) %s", name, STR(condition)); \
    } while (0)

#define streq(str1, str2) (strcmp(str1, str2) == 0)

#endif // !_TEST_H
