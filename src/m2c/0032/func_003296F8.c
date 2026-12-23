#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));

extern void *func_0016533C(u16 *);
extern void *func_00165518(void *, s128 *, s128, s128);
extern void func_0020C0F8(f32, f32, f32, f32);
extern s32 func_0032968C(s32, s32);
extern s32 func_00343800(void *);
extern void func_00349B50(void *, const char *);
extern void Octaword_fromText(s128 *, const char *);
extern const char D_0070BDE0[], D_0070C038[], D_0070C050[], D_0070C068[];

void func_003296F8(void *self)
{
    s128 storage[3];
    const char *text;
    s128 *name;
    void *item;
    s32 entry;
    /* matching device: retain the bits of 1.0f in s1 across the calls. */
    register s32 one asm("s1") = 0x3F800000;
    s32 owner = M2C_FIELD(self, s32 *, 4);

    if (M2C_FIELD(self, s32 *, 0xA4) > 0) {
        func_0020C0F8(0.2f, 2.0f, 0.3f, 0.0f);
        func_00349B50((void *)(owner + 0x3D0), D_0070C038);
        if (func_00343800((void *)owner))
            text = D_0070C050;
        else
            text = D_0070BDE0;
    } else {
        text = D_0070C068;
    }
    name = storage + 1;
    if (text) {
        v4si lo, hi;

        /* matching device: prepare the name address in the branch delay slot. */
        __asm__("" : : "r"(name));
        Octaword_fromText(name, text);
        /* matching device: pack (1, 1, 1, 0) from scalar words before combining halves. */
        __asm__("ppacw %0,%1,%1" : "=r"(lo) : "r"(one));
        /* matching device: form the high pair with W cleared. */
        __asm__("ppacw %0,%1,%2" : "=&r"(hi) : "r"(0), "r"(one));
        hi = __builtin_mips5900_ppacw(hi, lo);
        func_00165518(storage, name, 0, (s128)hi);
        item = func_0016533C((u16 *)storage);
        entry = owner + (func_0032968C((s32)self, M2C_FIELD(self, s32 *, 0xA8)) << 6);
        M2C_FIELD(item, s32 *, 8) = entry + 0x4C0;
        M2C_FIELD(item, s32 *, 0xC) = entry + 0x4B0;
        M2C_FIELD(item, s32 *, 0) = -1;
        M2C_FIELD(item, s32 *, 4) = 1;
    }
}
