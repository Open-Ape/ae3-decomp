/* matching device: -fno-regmove keeps the packed pairs separate from the loop counters. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* The two quadwords are the name return slot passed to the child methods. */
typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void func_00103AB0(void *, const void *, s128, s32);
s32 func_00103E60(void *, void *, s32);
void func_001043E8(void *, s32, s32);
void func_00105300(void *);
s32 func_00105800(void);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, const Name *, void *, s32);
void func_0010EFE0(void *, const char *);
void func_00275DD8(void *, Name *);
void func_00275E64(void *, Name *);
void func_00276234(void *, const s128 *);
void func_0027651C(void *, s32);
void func_00276538(void *, s128);
void func_0035AB88(Name *, const char *);
void func_00457228(void *);
extern char D_00630408[], D_006A3FC8[], D_006BA9A8[], D_006BACA0[], D_006BB090[], D_006BB098[];

void func_00456648(u8 *self)
{
    Name name;
    s128 vec;
    /* matching device: prepare the name destination in a0 with the scalar zero in s1. */
    register s32 zero asm("s1") = 0;
    register Name *dst asm("a0") = &name;
    asm("" : "+r"(dst) : "r"(zero));
    /* matching device: pack the low zero words for the outer pack after the name call. */
    s128 pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: start the first loop counter in s2 in the name call delay slot. */
    register s32 remaining asm("s2") = 3;
    asm("" : "+r"(remaining));
    /* matching device: retain the scalar and its packed pair across the call. */
    asm("" : "+r"(pair), "+r"(zero));
    func_0035AB88(dst, D_006BB090);
    u8 *entry = self + 0x1A0;
    func_00103AB0(self, &name, m2c_ee_ppacw_bits(pair, pair), 6);
    *(void **)self = D_006A3FC8;
    func_00105300(self + 0x130);
    /* matching device: keep the two initial state stores after the setup call. */
    asm volatile("");
    M2C_FIELD(self, s32 *, 0x19C) = zero;
    M2C_FIELD(self, s32 *, 0x198) = -1;
    do {
        --remaining;
        func_0010D3DC(entry);
        entry += 0xE0;
    } while (remaining != -1);

    entry = self + 0x520;
    /* matching device: reuse s1 for the second loop counter. */
    register s32 count asm("s1") = 3;
    do {
        --count;
        func_0010D3DC(entry);
        entry += 0xE0;
    } while (count != -1);

    func_0010D530(self + 0x8A0);
    const char *text = D_006BB098;
    /* matching device: retain a fresh scalar zero in s2 for the two vectors below. */
    register s32 z asm("s2") = 0;
    /* matching device: keep the name address live across the remaining initializers. */
    asm("" : "+r"(text));
    func_0010D530(self + 0x920);
    func_0010D530(self + 0x9A0);
    func_0010D530(self + 0xA20);
    func_0010D530(self + 0xAA0);
    func_0010D530(self + 0xB20);
    func_0010D530(self + 0xBA0);
    func_0010D530(self + 0xC20);
    func_0010D530(self + 0xCA0);
    func_0010D530(self + 0xD20);
    func_0010D530(self + 0xDA0);

    void *child = _Znwj(0x1F0);
    func_0035AB88(&name, text);
    func_0010E4CC(child, self, &name, D_00630408, 2);
    M2C_FIELD(self, void **, 0xE0) = child;
    func_0035AB88(&name, text);
    func_00275DD8(M2C_FIELD(self, void **, 0xE0), &name);
    func_0035AB88(&name, text);
    /* matching device: form the low zero pair in s0 after the last name write. Only words 0 and 2 are used. */
    register s128 low asm("s0");
    asm("ppacw %0,%1,%1" : "=r"(low) : "r"(z), "m"(name));
    func_00275E64(M2C_FIELD(self, void **, 0xE0), &name);
    vec = m2c_ee_ppacw(low, low);
    func_00276234(M2C_FIELD(self, void **, 0xE0), &vec);
    func_00276538(M2C_FIELD(self, void **, 0xE0), m2c_ee_ppacw(m2c_ee_ppacw_bits(z, 0x3F800000), low));

    func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BA9A8);
    self[0x79] = 1;
    self[0x7A] = 1;
    func_0027651C(M2C_FIELD(self, void **, 0xE0), 0);
    func_00457228(self);
    M2C_FIELD(self, s32 *, 0x194) = func_00103E60(self, D_006BACA0, func_00105800());
    func_001043E8(self, 1, 1);
    self[0x190] = 0;
}
