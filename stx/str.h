#ifndef STX_STR_H_
#define STX_STR_H_

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "types.h"

#define MIN_STR_CAPACITY 8

typedef struct {
    char* cstr;
    usize len;
    usize capacity;
} String;

String* string_new(char* cstr);
size_t string_len(String* s);

void string_append(String* s, char c);
void string_cat(String* s, char* cstr);

void string_inspect(String* s);

void string_free(String** s);

/* Just for dev */ #define STX_STR_IMPLEMENTATION

#ifdef STX_STR_IMPLEMENTATION
String* string_new(char* cstr)
{
    if (cstr == NULL)
    {
        cstr = "";
    }

    usize len = strlen(cstr);
    usize capacity = fmax(len * 2, MIN_STR_CAPACITY);

    String* newstr = malloc(sizeof(*newstr));
    assert(newstr != NULL || "Buy more RAM!");

    newstr->cstr = malloc(capacity);
    assert(newstr->cstr != NULL || "Buy more RAM!");

    memcpy(newstr->cstr, cstr, len);
    newstr->cstr[len] = '\0';
    newstr->len = len;
    newstr->capacity = capacity;

    return newstr;
}

static void string_extend(String* s, usize amount)
{
    assert(s != NULL);
    s->capacity += amount;
    s->capacity *= 1.5;
    char* ns = realloc(s->cstr, s->capacity);
    assert(ns != NULL || "Buy more RAM!");
    s->cstr = ns;
}

void string_append(String* s, char c)
{
    assert(s != NULL);
    // + 1 to take null terminator into account
    if (s->len + 1 >= s->capacity)
    {
        string_extend(s, 1);
    }

    s->cstr[s->len++] = c;
    s->cstr[s->len] = '\0';
}

void string_cat(String* s, char* cstr)
{
    assert(s != NULL);
    usize extra_len = strlen(cstr);
    if (s->len + extra_len >= s->capacity)
    {
        string_extend(s, extra_len);
    }

    memcpy(&s->cstr[s->len], cstr, extra_len);
    s->len += extra_len;
    s->cstr[s->len] = '\0';
}

void string_inspect(String* s)
{
    if (s == NULL)
    {
        printf("String { NULL }\n");
        return;
    }
    printf("String (%zu) {\n", s->len);
    printf("  .cstr = \"%s\"\n", s->cstr);
    printf("  .len = %zu\n", s->len);
    printf("  .capacity = %zu\n", s->capacity);
    printf("}\n");
}

size_t string_len(String* s)
{
    return s == NULL ? 0 : s->len;
}

void string_free(String** s)
{
    free((*s)->cstr);
    (*s)->cstr = NULL;
    free((*s));
    *s = NULL;
}
#endif // STX_STR_IMPLEMENTATION

#endif // STX_STR_H_
