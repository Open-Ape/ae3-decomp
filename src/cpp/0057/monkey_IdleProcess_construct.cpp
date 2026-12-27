#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

/* Two 32-byte keys are selected from the owner fields at +0x10 and +8. */
extern M2C_UNK monkey_IdleProcess_vtable;
typedef struct { s32 a, b; } State;
extern const State D_007081D0;

/* matching device: test the high half only after the low half compares equal to zero. */
static inline s32 emptyKey(s128 lo, const s128 *hi)
{
    s32 empty = 0;
    if (emptyNameAsm4(lo))
        empty = emptyNameAsm4(*hi) != 0;
    return empty;
}

extern "C" void monkey_IdleProcess_construct(void *self, void *owner)
{
    State initial;
    s128 first;
    s128 second;
    s32 remaining;
    void *fallback;
    void *primary;

    M2C_FIELD(self, void **, 4) = owner;
    initial = D_007081D0;
    M2C_FIELD(self, State *, 8) = initial;
    /* matching device: publish the table after both state words. */
    M2C_UNK *vt = &monkey_IdleProcess_vtable;
    asm("" : "+r"(vt) : "m"(M2C_FIELD(self, State *, 8)));
    M2C_FIELD(self, M2C_UNK **, 0) = vt;
    /* matching device: keep the two-element initialization loop after table publication. */
    asm("addiu %0,$0,2" : "=r"(remaining) : "m"(M2C_FIELD(self, State *, 8)),
                                       "m"(M2C_FIELD(self, M2C_UNK **, 0)));
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    while (remaining-- != 0) {}
    M2C_FIELD(self, s32 *, 0x88) = 0;
    primary = M2C_FIELD(owner, void **, 0x10);
    fallback = M2C_FIELD(owner, void **, 8);

    if (M2C_FIELD(owner, s32 *, 0x40) != 0) {
        M2C_FIELD(self, s32 *, 0x80) = 0;
        return;
    }
    if (M2C_FIELD(owner, s32 *, 0x34) != 0) {
        if ((u8)emptyKey(M2C_FIELD(primary, s128 *, 0x100), &M2C_FIELD(primary, s128 *, 0x110)) == 0) {
            M2C_FIELD(self, s32 *, 0x80) = 1;
            /* matching device: reload the low half before copying the high half. */
            M2C_FIELD(self, s128 *, 0x20) = M2C_FIELD(primary, volatile s128 *, 0x100);
            M2C_FIELD(self, s128 *, 0x30) = M2C_FIELD(primary, s128 *, 0x110);
            return;
        }
    }

    M2C_FIELD(self, s32 *, 0x80) = 0;
    first = M2C_FIELD(fallback, s128 *, 0x120);
    if ((u8)emptyKey(first, &M2C_FIELD(fallback, s128 *, 0x130)) == 0) {
        M2C_FIELD(self, s32 *, 0x80) = 1;
        M2C_FIELD(self, s128 *, 0x20) = first;
        M2C_FIELD(self, s128 *, 0x30) = M2C_FIELD(fallback, s128 *, 0x130);
        second = M2C_FIELD(fallback, s128 *, 0x140);
        if ((u8)emptyKey(second, &M2C_FIELD(fallback, s128 *, 0x150)) == 0) {
            M2C_FIELD(self, s128 *, 0x40) = second;
            M2C_FIELD(self, s32 *, 0x80) = 2;
            M2C_FIELD(self, s128 *, 0x50) = M2C_FIELD(fallback, s128 *, 0x150);
        }
    }
}
