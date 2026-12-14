#ifndef _HMAP_H
#define _HMAP_H

#include "stx/types.h"

// Usage example:
//
// struct HMapEntry {
//      char* key;
//      int value;
//      struct HMapEntry* next;
// }
//
// HMapEntry** map;
// hmap_alloc(map, 100);
//
// hmap_set("hello", 2);
// char* s = hmap_get("hello");

typedef struct HMapEntry HMapEntry;
// expect the above struct to be defined like
// struct HMapEntry {
//      type key;
//      type value;
//      struct HMapEntry* next;
// }

typedef struct {
    usize capacity;
    usize size;
    usize key_size;
} HMapHeader;

#ifdef STX_HMAP_IMPLEMENTATION

#define hmap_alloc(entries, capacity)                                  \
    do                                                                 \
    {                                                                  \
        HMapHeader* hdr =                                              \
            malloc(sizeof(HMapHeader) + capacity * sizeof(HMapEntry)); \
        hdr->capacity = capacity;                                      \
        hdr->size = 0;                                                 \
                                                                       \
        entries = (HMapEntry**)(hdr + 1);                              \
    } while (0)

#define hdr(entries) ((HMapHeader*)entries - 1)

static unsigned long long hash(const byte* str, usize len)
{
    unsigned long long hash = 5381;

    for (usize i = 0; i < len; i++)
    {
        int c = str[i];
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash;
}

static usize key_to_index(HMapHeader* map, byte* key, usize key_size)
{
    return hash(key, key_size) % map->capacity;
}

#define find_entry(map, key, entry)                            \
    do                                                         \
    {                                                          \
        size_t idx = key_to_index(map, key, sizeof());         \
                                                               \
        HMapEntry** entry = &map->entries[idx];                \
        while ((*entry) != NULL)                               \
        {                                                      \
            if (strncmp((*entry)->key, key, strlen(key)) == 0) \
            {                                                  \
                *pp_entry_out = entry;                         \
                return (*entry)->count;                        \
            }                                                  \
            entry = &(*entry)->next;                           \
        }                                                      \
                                                               \
        *pp_entry_out = entry;                                 \
                                                               \
        return -1;                                             \
    } while (0)

#define hmap_set(entries, key, value) \
    do                                \
    {                                 \
        hdr(entries)->                \
    } while (0);

#undef hdr

#endif // STX_HMAP_IMPLEMENTATION

#endif // _HMAP_H
