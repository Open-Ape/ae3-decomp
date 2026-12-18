/* matching device: use -Os -G0 -fno-optimize-sibling-calls to reproduce the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4(void *);
void func_0016525C(u16 *, s32);
void *func_0025F0CC(void);
void func_0025F1BC(void *, s32);
void func_002801EC(void *, s32);
void *func_00281870(void);
void *func_00281994(void *);
void func_005122C8(void *, s32, u32);
void func_005122F0(s32, s32, s32);
void func_00512344(void *);
void func_005123EC(s32, s32, s32);
void func_0051247C(void *);

/* The two buffer layouts are inferred from the release calls and element strides. */
void func_002615C8(u8 *object)
{
    u8 *base = object;
    /* matching device: derive the second buffer from the incoming pointer before reusing a0. */
    asm("" : "+r"(base));
    u8 *second = object + 0x90;
    u8 *state = base + 0xA8;
    /* matching device: keep the first lookup result in v0 until both addresses are ready. */
    register void *context asm("v0") = func_00281870();
    /* matching device: use s4 for the first buffer across the release calls. */
    register u8 *first asm("s4") = base + 0x58;
    /* matching device: form s4 before the second lookup's delay slot. */
    asm("" : "+r"(first));
    /* matching device: forward the context after forming both saved addresses. */
    asm("" : "+r"(context) : "r"(first), "r"(state));

    void *manager = func_00281994(context);
    func_002801EC(manager, M2C_FIELD(base, s32 *, 0x40));
    s32 id = M2C_FIELD(base, s32 *, 0x44);
    if (id != 0) {
        func_002801EC(manager, id);
    }
    id = M2C_FIELD(base, s32 *, 0x48);
    if (id != 0) {
        func_002801EC(manager, id);
    }
    if (M2C_FIELD(base, s32 *, 0x54) >= 0) {
        func_0025F1BC(func_0025F0CC(), M2C_FIELD(base, s32 *, 0x54));
    }
    if (func_001651E4(state) != 0) {
        func_0016525C((u16 *)state, 3);
    }
    func_0051247C(base + 0xA0);
    func_005123EC(M2C_FIELD(base, s32 *, 0x94), M2C_FIELD(base, s32 *, 0x98), 0);
    func_00512344(second);
    func_005122F0(M2C_FIELD(base, s32 *, 0x5C), M2C_FIELD(base, s32 *, 0x60), 0);
    /* matching device: leave the reloaded base in t6 while computing the capacity. */
    register s32 begin asm("t6") = M2C_FIELD(base, s32 *, 0x5C);
    func_005122C8(first, begin, ((M2C_FIELD(base, s32 *, 0x64) - begin) >> 4) * 0xAAAAAAAB);
}
