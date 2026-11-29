// gcc ./examples/strings.c -o strings -I. -std=gnu99 -lm

#define STX_STR_IMPLEMENTATION
#include "stx/str.h"

int main(void)
{
    String* str = string_new("Hello");
    string_append(str, ',');

    string_cat(str, " World!");

    printf("%s\n\n", str->cstr);

    string_inspect(str);

    string_free(&str);
    return 0;
}
