#include "common.h"

void _ZdaPv(void *);
s8 *_Znaj(u32);
s32 func_00276370(void *);

/* Fields inferred from the initial stores and the final index count. */
typedef struct {
    void *model;
    s32 *indices;
    s32 count;
    _Bool active;
} Link;

/* matching device: -O2 -G0 -fno-schedule-insns preserves the three loop layouts. */
void func_00180114(Link *link, void *model, s32 *indices, s32 count)
{
    /* matching device: reuse t6 for the input cursor and the scan index. */
    register s32 *input asm("t6");
    register s32 index asm("t6");
    /* matching device: keep the running count in t5 and store the final count in t7. */
    register s32 used asm("t5");
    register s32 total asm("t7");
    /* matching device: replace each byte address in t7 with the byte itself. */
    register s8 *slot asm("t7");

    link->model = model;
    link->active = 1;
    link->indices = indices;
    link->count = count;
    s32 size = func_00276370(model);
    s8 *marks = _Znaj(size);
    if (size > 0) {
        s32 i = 0;
        do {
            marks[i] = 0;
            i++;
        } while (i < size);
    }
    if (count > 0) {
        /* matching device: the explicit back edge puts the next read in the taken branch slot. */
        s32 remaining = count;
        input = indices;
        s32 i;
    mark:
        i = *input++;
        /* matching device: finish the index read before marking its slot. */
        asm volatile("" : : "r"(i) : "memory");
        if (i >= 0)
            marks[i] = 1;
        if (--remaining)
            goto mark;
    }

    total = 0;
    if (size > 0) {
        /* matching device: clear the scan index independently and copy the initial count. */
        asm("move %0,$0" : "=r"(index));
        asm("move %0,%1" : "=r"(used) : "r"(total));
        s32 *output = indices;
        do {
            slot = &marks[index];
            /* matching device: free t7 for the continuation test after reading the mark. */
            register s32 marked asm("t7") = *slot;
            if (__builtin_expect(marked != 0, 0)) {
                *output = index;
                used++;
                output++;
            }
            index++;
        } while (index < size);
        total = used;
    }
    link->count = total;
    if (marks)
        _ZdaPv(marks);
}
