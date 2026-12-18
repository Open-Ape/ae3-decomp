#include "common.h"

/* The two indirect calls use slots 2 and 0 of different tables. */
typedef struct Item Item;
struct Item { s32 (**vt)(Item *); };
typedef struct Table Table;
struct Table { Item *(**vt)(Table *, s128); };
extern s32 func_00221644(void);
typedef struct Entry Entry;
typedef struct Key Key;
extern Entry *func_0020B130(const Key *);
extern void func_0020AF68(void *);
extern s128 D_006F9B80;

s32 func_00545614(u8 *self)
{
    /* matching device: keep the result in t6 across the shared exit. */
    register s32 result asm("t6");
    Table *table = (Table *)func_00221644();
    u32 *entry = (u32 *)func_0020B130((const Key *)(self + 0x60));
    *(u32 **)(self + 0xB8) = entry;
    if (!entry) {
        func_0020AF68(self);
        result = 0;
    } else {
        s32 ok = entry[0x4C / 4] < 2;
        /* matching device: retain the byte mask on the comparison. */
        __asm__("" : "+r"(ok));
        result = 0;

        if (ok & 0xFF) {
            Item *item = table->vt[2](table, D_006F9B80);
            result = 0;

            if (item) {
                *(s32 *)(self + 0xB4) = item->vt[0](item);
                result = 1;
            }
        }
    }
    /* matching device: make the final t6 value available to the epilogue. */
    __asm__("" : "+r"(result));
    return result;
}
