/* matching device: -O2 -G0 -fno-schedule-insns --param max-pending-list-length=8 preserves the retail instruction order. */
#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    s32 f4;
    State state;
    s32 f10;
    u8 pad14[0x1C];
    u128 pos;
    u8 pad40[0x14];
    s32 f54;
    u8 pad58[0x1C];
    _Bool f74;
} Obj;

extern State D_00704A18;
extern char monkey_JumpProcess_vtable[];
void monkey_JumpProcess_begin(Obj *p, s32 arg);

/* Prepares a jump to a point with a row of the jump settings; the last value says whether it leads into or out of the
 * water. */
void monkey_JumpProcess_construct(Obj *p, s32 a1, u128 pos, s32 a3, s32 f10)
{
    /* matching device: retain the stack copy of the initial state. */
    State copy;
    s32 first, second;
    p->pos = pos;
    p->f74 = 0;
    first = D_00704A18.first;
    second = D_00704A18.second;
    p->state.first = first;
    p->state.second = second;
    /* matching device: constrain the lifetime of p. */
    __asm__("" : "+r"(p) : : "memory");
    p->f4 = a1;
    p->vt = monkey_JumpProcess_vtable;
    /* matching device: preserve the ordering of adjacent operations. */
    __asm__ volatile("");
    p->f10 = f10;
    copy.first = first;
    copy.second = second;
    p->f54 = 0;
    monkey_JumpProcess_begin(p, a3);
}
