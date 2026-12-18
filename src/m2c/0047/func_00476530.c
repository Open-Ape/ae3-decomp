#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

void func_00103AB0(void *, const void *, s128, s32);
void func_00105300(void *);
void func_0010732C(void *);
void func_0010B2AC(void *, s32);
void func_0010BCD0(void);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_00207F90(s32);
void func_0026CCF0(f32);
/* The output pointer represents the 32-byte name return slot. */
void func_0035AB88(Name *, const char *);

extern M2C_UNK D_006A4D88;
extern M2C_UNK D_006C01C8;
extern M2C_UNK D_006C01D8;

void func_00476530(void *self) {
    Name name;
    s128 pair;
    void *member;
    s32 count;
    void *entry;

    /* matching device: bind the shared zero in s1 before forming the name output in a0. */
    register s32 zero asm("s1") = 0;
    register Name *dst asm("a0") = &name;
    asm("" : "+r"(dst) : "r"(zero));

    /* matching device: retain the packed pair and scalar across the name call. */
    pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: keep both zero forms live. */
    asm("" : "+r"(pair), "+r"(zero));
    member = self + 0x130;
    /* matching device: separate the member address from the earlier pair. */
    asm("" : "+r"(member), "+r"(pair));
    func_0035AB88(dst, (const char *)&D_006C01C8);
    entry = self + 0x2B0;
    func_00103AB0(self, &name, m2c_ee_ppacw_bits(pair, pair), 6);
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006A4D88;
    func_00105300(member);
    func_0010732C(self + 0x190);
    M2C_FIELD(self, s32 *, 0x1C4) = zero;
    M2C_FIELD(self, s32 *, 0x1C0) = -1;
    count = 3;
    func_0010D3DC(self + 0x1D0);
    do {
        count -= 1;
        func_0010D3DC(entry);
        entry += 0xE0;
    } while (count != -1);
    func_0010D530(self + 0x630);
    func_0010D530(self + 0x6B0);
    func_0010D530(self + 0x730);
    func_0010D530(self + 0x7B0);
    func_0010B2AC(self + 0x1C0, (s32)&D_006C01D8);
    func_0026CCF0(0.0001f);
    M2C_FIELD(self, s32 *, 0x124) = 0;
    M2C_FIELD(self, s32 *, 0x128) = 0;
    func_0010BCD0();
    func_00207F90((s32)member);
}
