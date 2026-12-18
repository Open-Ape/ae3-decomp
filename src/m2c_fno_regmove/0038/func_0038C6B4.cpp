/* matching device: -fno-regmove preserves the two extraction registers. */
#include "common.h"

/* Layout inferred from the group, flag and vector accesses. */
struct Motion {
    void *group;
    u8 active;
    f32 time;
    u8 pad[0x14];
    u128 pos, target;
    f32 value;
};

/* matching device: each element reference occupies a 16-byte stack slot. */
struct __attribute__((aligned(16))) Lane {
    u128 *vec;
    s32 index;
    Lane(u128 &v, s32 i) : vec(&v), index(i) {}
    operator f32() const
    {
        u128 word;
        f32 value;
        /* matching device: select the requested word using the EE shift register. */
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
                : "=r"(word) : "r"(index * 4), "r"(*vec));
        /* matching device: keep the low word in the same register for the transfer to the FPU. */
        __asm__ ("sll %0,%1,0" : "=r"(value) : "0"(word));
        return value;
    }
};

extern "C" {
void func_0038D9CC(void *, s32);
void func_0038EBB8(void *, f32, f32);
void func_0038DBF8(void *, f32, u8);
void func_0038EFC8(s32, f32);
}

extern "C" void func_0038C6B4(Motion *m)
{
    if (m->group && m->active) {
        func_0038D9CC(m->group, 8);
        void *group = m->group;
        func_0038EBB8(group, Lane(m->pos, 0), Lane(m->pos, 1));
        func_0038DBF8(m->group, m->value, 0);
        func_0038EFC8((s32)m->group, m->time);
    }
}
