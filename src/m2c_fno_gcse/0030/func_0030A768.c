/* matching device: compile with -Os -G0 -fno-gcse to preserve instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
void func_0025B550(void *);
void func_0028E6A4(void *);
Obj *func_00556710(void *, s32, Pair, s32);
extern u8 D_006B0AF0[];
extern u8 D_00704750[];
/* matching device: request the unaligned pair load used for the third argument. */
extern struct { Pair value; } __attribute__((packed)) D_00704748;

void func_0030A768(void *self)
{
    u32 row;
    s32 *p;
    /* matching device: keep the next row in t6 across the loop branch. */
    register s32 next asm("t6");
    s32 offset;
    s32 i;
    s32 remaining;
    s32 column;

    func_0025B550(self);
    *(void **)self = D_006B0AF0;
    func_0028E6A4(self + 0x238);
    M2C_FIELD(self, s32 *, 0x790) = 0;
    p = self + 0x794;
    remaining = 1;
    do {
        *p = 0;
        remaining--;
        p++;
    } while (remaining != -1);

    next = 0;
    i = next;
    do {
        row = i;
        column = 0;
        do {
            int twice = row * 2;
            offset = (twice + column) * 4;
            column++;
            M2C_FIELD(offset + (s32)self, s32 *, 0x740) = 0;
        } while (column < 2);
        next = row + 1;
        /* matching device: preserve the row copy at the loop boundary. */
        __asm__("" : "+r"(next));
        i = next;
    } while (next < 2);
    func_00556710(self, (s32)D_00704750, D_00704748.value, 0x10);
}
