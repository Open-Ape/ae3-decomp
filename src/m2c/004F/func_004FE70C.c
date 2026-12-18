#include "common.h"

/* Layout inferred from the 0x80 stride, four quadwords and a trailing copy. */
typedef struct {
    void **table;
    s32 field04, field08, field0C;
    u8 flag, active;
    u8 pad[0xE];
    s128 data[4];
    u8 tail[0x20];
} Entry;

void func_004FE88C(u8 *, s32, s32, u8, s32);
void func_00240D1C(void *, void *);
extern void *D_006AEB98[];

/* Both callers pass zero in a3. */
Entry *func_004FE70C(Entry *first, Entry *end, Entry *out, s32 unused)
{
    Entry *cursor = first;
    if (first != end) {
        Entry *dst = out;
        /* matching device: save the destination before the source. */
        __asm__("" : "+r"(dst) :: "memory");
        /* matching device: keep the saved source separate from the stack cursor. */
        __asm__("" : "+r"(first) :: "memory");
        Entry *src = first;
        do {
            if (dst) {
                func_004FE88C((u8 *)dst, 0, dst->field08, dst->flag, dst->field0C);
                dst->data[0] = src->data[0];
                dst->table = D_006AEB98;
                dst->data[1] = src->data[1];
                dst->data[2] = src->data[2];
                dst->data[3] = src->data[3];
                func_00240D1C(dst->tail, src->tail);
                dst->active = 0;
                dst->flag = 0xFF;
            }
            dst++;
            Entry *next = cursor + 1;
            cursor = next;
            /* matching device: retain the stack copy without a volatile store. */
            __asm__("" :: "m"(cursor));
            src = next;
        } while (src != end);
        out = dst;
    }
    return out;
}
