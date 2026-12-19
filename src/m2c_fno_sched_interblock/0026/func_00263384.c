#include "common.h"
#include "mmi.h"

/* The default name and the 0x30-byte records use two quadwords as a key. */
typedef struct {
    u128 low, high;
} Name;

typedef struct {
    Name name;
    u8 data[16];
} Record;

typedef struct {
    u8 pad[0x5C];
    Record *begin;
    Record *end;
    u8 pad64[12];
    Name fallback;
} Table;

u32 func_00263384(const Table *table, const Name *key)
{
    /* matching device: -fno-sched-interblock keeps the candidate address in t6.
     * Keep the low key in t2 and the branch predicate in t7. */
    register u128 low asm("t2") = key->low;
    register s32 match asm("t7");
    u32 index, result;

    /* matching device: finish the default-name test in t6 before the loop reuses it. */
    register s32 hit asm("t6") = 0;
    if (EQ128(table->fallback.low, low)) {
        u128 other;
        /* matching device: issue the high key load before reading the candidate into t7. */
        asm("lq %0,%1" : "=r"(other) : "m"(key->high));
        register u128 candidate asm("t7") = table->fallback.high;
        /* matching device: normalize the upper comparison in the same register as the default. */
        asm("sltu %0,$0,%1" : "=r"(hit) : "r"(EQ128(candidate, other)));
    }
    match = hit & 0xFF;
    result = 0xFFFF;
    index = 0;
    while (!match) {
        /* matching device: hold the table base in t5 until the indexed addition. */
        register const Record *begin asm("t5") = table->begin;
        if (index >= (u32)(table->end - begin)) {
            result = -1U;
            /* matching device: isolate the failure result from the preceding predicate. */
            asm volatile("" ::: "t7");
            break;
        }

        s32 equal = 0;
        /* matching device: reuse t6 for both halves of this record. */
        register const Record *entry asm("t6") = begin + index;
        asm("" :: "r"(entry));
        if (EQ128(entry->name.low, low))
            equal = EQ128(entry->name.high, key->high) != 0;
        result = index;
        match = equal & 0xFF;
        index++;
    }
    return result;
}
