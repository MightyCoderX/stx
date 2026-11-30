#include <assert.h>
#include <signal.h>
#include <string.h>

#include "stx/str.h"
#include "stx/types.h"
#include "test.h"

void check_nul_term(String* str, usize len)
{
    assert(strnlen(str->cstr, len + 1) == len);
}

void test_string_new(void)
{
    char* cstr = "hello";
    usize len = strlen(cstr);
    String* str = string_new(cstr);
    assert(streq(str->cstr, cstr));
    TEST("non NULL cstr", str->len == len);
    TEST("non NULL cstr", str->capacity >= str->len);
    check_nul_term(str, len);

    string_free(&str);

    str = string_new(NULL);
    TEST("NULL cstr", streq(str->cstr, ""));
    TEST("NULL cstr", str->len == 0);
    TEST("NULL cstr", str->capacity == MIN_STR_CAPACITY);
    check_nul_term(str, 0);

    string_free(&str);
}

void test_string_append(void)
{
    char* cstr = "hello";
    usize len = strlen(cstr);
    usize exp_capacity = len * 2;
    String* str = string_new(cstr);

    string_append(str, '!');
    TEST("single char", streq(str->cstr, "hello!"));
    TEST("single char", str->len == len + 1);
    TEST("single char", str->capacity == exp_capacity);
    check_nul_term(str, len + 1);

    string_append(str, ' ');
    string_append(str, ' ');
    string_append(str, ' ');
    string_append(str, ' ');
    TEST("single char", str->capacity == (usize)((exp_capacity + 1) * 1.5));

    len = str->len;
    for (int i = 0; i < 1000; i++)
    {
        string_append(str, 'A');
    }
    TEST("multiple chars", str->len == len + 1000);
    TEST("multiple chars", str->capacity > len);

    string_free(&str);
}

void test_string_cat(void)
{
    char* cstr = "hello";
    usize len = strlen(cstr);
    String* str = string_new(cstr);

    char* ext = ", world!";
    usize ext_len = strlen(ext);
    string_cat(str, ext);
    TEST("single short string", streq(str->cstr, "hello, world!"));
    TEST("single short string", str->len == len + ext_len);

    len += ext_len;

    ext = "AAAAAAA";
    ext_len = strlen(ext);
    for (int i = 0; i < 1000; i++)
    {
        string_cat(str, ext);
    }
    TEST("multiple short strings", str->len == len + (ext_len * 1000));
    TEST("multiple short strings", str->capacity >= str->len);

    string_free(&str);
}

void test_string_startswith(void)
{
    String* str = string_new("Hello, world!");
    TEST("string longer than prefix", string_startswith(str, "Hello") == true);
    string_free(&str);

    str = string_new("Hello!");
    TEST("string same length as prefix",
        string_startswith(str, "Hello!") == true);
    string_free(&str);

    str = string_new("Hell");
    TEST("string shorter than prefix",
        string_startswith(str, "Hello!") == false);
    string_free(&str);
}

void test_string_endswith(void)
{
    String* str = string_new("Hello, world!");
    TEST("string longer than suffix", string_endswith(str, "world!") == true);
    string_free(&str);

    str = string_new("Hello!");
    TEST("string same length as suffix",
        string_endswith(str, "Hello!") == true);
    string_free(&str);

    str = string_new("world!");
    TEST("string shorter than suffix",
        string_endswith(str, ", world!") == false);
    string_free(&str);
}

void test_string_contains(void)
{
    String* str = string_new("Hello, world!");
    TEST("string longer than needle", string_contains(str, "lo, worl") == true);
    string_free(&str);

    str = string_new("Hello!");
    TEST("string same length as needle",
        string_contains(str, "Hello!") == true);
    string_free(&str);

    str = string_new("world!");
    TEST("string shorter than needle",
        string_contains(str, "llo, world") == true);
    string_free(&str);
}

void test_string_equals(void)
{
    TODO("implement test!");
}

void test_string_toupper(void)
{
    TODO("implement test!");
}

void test_string_tolower(void)
{
    TODO("implement test!");
}

void test_string_totitle(void)
{
    TODO("implement test!");
}

void test_string_upper(void)
{
    TODO("implement test!");
}
void test_string_lower(void)
{
    TODO("implement test!");
}
void test_string_title(void)
{
    TODO("implement test!");
}

void test_string_sub(void)
{
    TODO("implement test!");
}

void test_string_free(void)
{
    String* str = string_new("hello");

    string_free(&str);

    TEST("free sets str to NULL", str == NULL);
}

void fail(int sig)
{
    (void)sig;
    FAIL("assertion");
    _exit(1);
}

void test_string(void)
{
    signal(SIGABRT, fail);

    printf("Testing string_new function:\n");
    test_string_new();
    printf("\n");

    printf("Testing string_append function:\n");
    test_string_append();
    printf("\n");

    printf("Testing string_cat function:\n");
    test_string_cat();
    printf("\n");

    printf("Testing string_free function:\n");
    test_string_free();
    printf("\n");

    test_string_startswith();
    test_string_endswith();
    test_string_contains();

    if (test_fail_count > 0)
    {
        printf("%d tests failed!\n", test_fail_count);
    }
}
