#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

void *_Znwj(u32);
void boss_bossBase_construct_base(void *, const void *, s128, s32);
s32 func_00103E60(void **, void *, void *);
void func_00105300(void *);
s32 func_00105800(void);
void boss_Util_MotionCamera_construct(void *, void *, s32, void *);
void func_00108990(M2C_UNK *, f32);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, const Name *, void *, s32);
void func_0010EFE0(u8 *, const char *);
void func_00275DD8(void *, s32);
void func_00275E64(void *, s32);
/* The output pointer represents the 32-byte name return slot. */
void Octaword_fromText(Name *, const char *);

void func_0045F3E8(void *);
extern M2C_UNK D_00630558;
extern M2C_UNK D_006A40A8;
extern M2C_UNK boss_StartDemo_vtable;
extern M2C_UNK D_006BB698;
extern M2C_UNK D_006BB7A0;
extern M2C_UNK D_006BB7D0;
extern M2C_UNK D_006BB7F0;
extern M2C_UNK D_006BB7F8;
extern M2C_UNK D_006BB9A0;
extern M2C_UNK D_006BB9B0;

void boss_StartDemo_construct(void *self) {
    Name name;
    s128 pair;
    void *child;
    void *item;
    u8 *entry;
    s32 count;
    /* matching device: keep the first loop counter in s3. */
    register s32 remaining asm("s3");
    void *next;

    /* matching device: bind the shared zero in s1 before forming the name output in a0. */
    register s32 zero asm("s1") = 0;
    register Name *dst asm("a0") = &name;
    asm("" : "+r"(dst) : "r"(zero));

    /* matching device: retain the packed pair and scalar across the name call. */
    pair = m2c_ee_ppacw_bits(zero, zero);
    remaining = 3;
    /* matching device: keep the counter in the call delay slot. */
    asm("" : "+r"(remaining));
    /* matching device: keep both zero forms live. */
    asm("" : "+r"(pair), "+r"(zero));
    Octaword_fromText(dst, (const char *)&D_006BB9A0);
    entry = self + 0x1B0;
    boss_bossBase_construct_base(self, &name, m2c_ee_ppacw_bits(pair, pair), 6);
    M2C_FIELD(self, M2C_UNK **, 0) = &boss_StartDemo_vtable;
    func_00105300(self + 0x130);
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("");
    M2C_FIELD(self, s32 *, 0x1A8) = zero;
    M2C_FIELD(self, s32 *, 0x1A4) = -1;
    do {
        remaining -= 1;
        func_0010D3DC(entry);
        entry += 0xE0;
    } while (remaining != -1);
    next = self + 0x5B0;
    func_0010D530(self + 0x530);
    count = 2;
    do {
        count -= 1;
        func_0010D530(next);
        next += 0x80;
    } while (count != -1);
    M2C_FIELD(self, s32 *, 0x194) = 0;
    M2C_FIELD(self, s32 *, 0x198) = 0;
    M2C_FIELD(self, s32 *, 0x1A0) = 0;
    M2C_FIELD(self, void **, 0x190) = 0;
    func_0045F3E8(self);
    item = _Znwj(0xF0);
    boss_Util_MotionCamera_construct(item, &D_006A40A8, 3, &D_006BB9B0);
    M2C_FIELD(self, void **, 0x190) = item;
    func_00108990(&D_006BB7A0, 0.0f);
    child = _Znwj(0x1F0);
    Octaword_fromText(&name, (const char *)&D_006BB7F0);
    func_0010E4CC(child, self, &name, &D_00630558, 1);
    M2C_FIELD(self, void **, 0xE0) = child;
    Octaword_fromText(&name, (const char *)&D_006BB7F0);
    func_00275DD8(M2C_FIELD(self, void **, 0xE0), (s32)&name);
    Octaword_fromText(&name, (const char *)&D_006BB7F0);
    func_00275E64(M2C_FIELD(self, void **, 0xE0), (s32)&name);
    func_0010EFE0(M2C_FIELD(self, void **, 0xE0), (const char *)&D_006BB698);
    M2C_FIELD(self, _Bool *, 0x79) = 1;
    M2C_FIELD(self, _Bool *, 0x7A) = 1;
    M2C_FIELD(self, s32 *, 0x19C) = func_00103E60(self, &D_006BB7D0, &D_006BB7F8);
    M2C_FIELD(self, s32 *, 0x1A0) = func_00103E60(self, &D_006BB7D0, (void *)func_00105800());
}
