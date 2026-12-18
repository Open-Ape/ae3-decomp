#include "common.h"

/* The eight-byte items supply an index into the byte table at offset 0xCC. */
typedef struct { s32 index, data; } Item;
typedef struct { Item *first; s32 count; } List;
extern u8 D_00649910[], D_00730A10[], D_00730CD0[];
void *_Znwj(u32);
void _ZdaPv(void *);
void _ZdlPv(void *);
void func_0025CC5C(List *, const u8 *);

void func_00146E14(void)
{
    s32 i;
    for (i = 0; i < 22; ++i) {
        List *list = _Znwj(8);
        func_0025CC5C(list, D_00730A10 + (i << 5));
        /* matching device: keep the result in t5 before and after the scan. */
        register s32 count asm("t5") = 0;
        s32 n = list->count;
        if (n > 0) {
            /* matching device: copy the incoming count when the list is nonempty. */
            asm("" : "+r"(count));
            Item *item = list->first;

            s32 j = 0;
            /* matching device: retain the running count in t3 beside the item index. */
            register s32 found asm("t3") = count;
            asm("" : "+r"(found) : "r"(j));
            do {
                if (D_00649910[item->index + 0xCC])
                    ++found;
                ++item;
                ++j;
            } while (j < n);
            count = found;
        }
        if (count == 0)
            D_00730CD0[i] = 0;
        else
            D_00730CD0[i] = 1;
        if (list) {
            if (list->first)
                _ZdaPv(list->first);
            _ZdlPv(list);
        }
    }
}
