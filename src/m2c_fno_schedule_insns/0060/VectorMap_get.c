/* matching device: -fno-schedule-insns keeps the key reads in loop order. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

/* The count is at 0xC0 after four 48-byte entries. */
typedef struct { u128 a, b; } Name;
typedef struct { Name name; s128 value; } Entry;
typedef struct { Entry entries[4]; s32 count; } List;

/* Point with the given name in a rope, such as start or end; the zero point if the name is not there. */
s128 VectorMap_get(List *list, const Name *key)
{
    int more;
    Name copy;
    int count = list->count;
    /* matching device: start the index in t5 before copying the second quadword. */
    int i = 0;
    __asm__("" : "+r"(i));
    copy = *key;
    key = &copy;
    if (count > 0) {
        do {
            /* matching device: read the low quadword into t7 before scaling the index. */
            register u128 low asm("t7") = key->a;
            __asm__("" : "+r"(low));
            Entry *entry = &list->entries[i];
            more = ++i < count;
            int found = 0;
            if (sameName(low, entry->name.a))
                found = sameName(key->b, entry->name.b) != 0;
            if ((u8)found)
                return entry->value;
        } while (more);
    }

    /* matching device: pack the fallback (0, 0, 0, 1) in t5 and t7. */
    s128 lo = m2c_ee_ppacw_bits(0, 0);
    register s128 hi asm("t7");
    __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(0x3F800000), "r"(0));
    return m2c_ee_ppacw(hi, lo);
}
