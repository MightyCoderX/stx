#ifndef STX_STR_H_
#define STX_STR_H_

#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "types.h"

#define MIN_STR_CAPACITY 8

typedef struct {
    char* start; // Pointer to the start of the allocation
    char* cstr; // Start of the actual string
    usize len;
    usize capacity;
} String;

String* string_new(char* cstr);
size_t string_len(String* s);

void string_append(String* s, char c);
void string_cat(String* s, char* cstr);

bool string_startswith(String* s, char* prefix);
bool string_endswith(String* s, char* suffix);
bool string_contains(String* s, char* needle);
bool string_equals(String* s1, String* s2);

void string_toupper(String* s);
void string_tolower(String* s);
void string_totitle(String* s);

String* string_upper(String* s);
String* string_lower(String* s);
String* string_title(String* s);

String* string_sub(String* s, usize start, usize end);

void string_inspect(String* s);

void string_free(String** s);

#ifdef STX_STR_IMPLEMENTATION
#include <math.h>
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

    newstr->start = malloc(capacity);
    assert(newstr->start != NULL || "Buy more RAM!");
    memcpy(newstr->start, cstr, len);
    newstr->start[len] = '\0';

    newstr->cstr = newstr->start;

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

bool string_startswith(String* s, char* prefix)
{
    return strncmp(s->cstr, prefix, strlen(prefix)) == 0;
}

bool string_endswith(String* s, char* suffix)
{
    char* sub = strstr(s->cstr, suffix);
    if (sub == NULL) return false;

    usize suffix_len = strlen(suffix);
    usize sublen = strlen(sub);

    if (sublen < suffix_len) return false;

    // FIX: loop bounds
    for (usize i = suffix_len - 1; i >= suffix_len; i--)
    {
        if (sub[i] != suffix[i]) return false;
    }

    return true;
}

bool string_contains(String* s, char* needle)
{
    char* sub = strstr(s->cstr, needle);
    return sub != NULL;
}

bool string_equals(String* s1, String* s2)
{
    usize n = fmin(s1->len, s2->len);
    return strncmp(s1->cstr, s2->cstr, n) == 0;
}

void string_toupper(String* s)
{
    assert(s != NULL);
    for (usize i = 0; i < s->len; i++)
    {
        s->cstr[i] = toupper(s->cstr[i]);
    }
}

void string_tolower(String* s)
{
    assert(s != NULL);
    for (usize i = 0; i < s->len; i++)
    {
        s->cstr[i] = tolower(s->cstr[i]);
    }
}

void string_totitle(String* s)
{
    bool upper = true;
    for (usize i = 0; i < s->len; i++)
    {
        char c = s->cstr[i];
        if (!isspace(c) && upper)
        {
            s->cstr[i] = toupper(c);
        }

        upper = isspace(c);
    }
}

String* string_upper(String* s)
{
    String* copy = string_new(s->cstr);
    string_toupper(copy);
    return copy;
}

String* string_lower(String* s)
{
    String* copy = string_new(s->cstr);
    string_tolower(copy);
    return copy;
}

String* string_title(String* s)
{
    String* copy = string_new(s->cstr);
    string_totitle(copy);
    return copy;
}

String* string_sub(String* s, usize start, usize end)
{
    usize sublen = end - start + 1;
    String* copy = string_new(s->cstr);
    string_extend(copy, sublen);
    copy->cstr[sublen] = '\0';
    string_cat(copy, s->cstr + start);
    return copy;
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
