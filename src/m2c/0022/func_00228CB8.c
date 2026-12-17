#include "common.h"

typedef struct { s32 data[4]; } Item;
typedef struct { u8 pad; Item *first, *last; } List;
typedef struct { s32 *first, *last, *end; u8 pad[0x14]; } Indices;
extern char D_00698E48[];
s32 func_00228A30(Item *);
void func_0048C0C0(Indices *, s32 *);
void func_0048C270(s32 *, s32);
s32 func_0036F508(void *, s32, s32);
s32 func_00228620(Item *, s32);

s32 func_00228CB8(List *list, s32 arg)
{
    Indices indices;
    s32 index;
    u32 i;
    indices.first = 0;
    indices.last = 0;
    indices.end = 0;
    i = 0;
next:
    if (i < (u32)(list->last - list->first)) goto test;
    if (indices.first == indices.last) {
        func_0048C270(indices.first, indices.end - indices.first);
        return 0;
    } else {
        s32 k = func_0036F508(D_00698E48, 0, indices.last - indices.first);
        /* matching device: add the byte offset to the array base in that order. */
        s32 selected = *(s32 *)((u32)indices.first + (k << 2));
        s32 result = func_00228620(&list->first[selected], arg);
        func_0048C270(indices.first, indices.end - indices.first);
        return result;
    }
test:
    if (func_00228A30(&list->first[i]) == 2) {
        index = i;
        func_0048C0C0(&indices, &index);
    }
    ++i;
    goto next;
}
