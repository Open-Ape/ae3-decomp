#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

int func_0023C194(void *, const void *, int);
void func_0023C898(void *, f32);
s32 func_0023CE90(void *);
M2C_UNK func_0023CF94();
s32 func_00260000(void *, void *, s32, f32);
s32 func_002601BC(void *, void *, f32);
M2C_UNK func_00261B90();
M2C_UNK func_00261D00();
void func_0026202C(void *, f32);
void func_00262370(void *, f32);
void func_002625D4(void *, f32);
M2C_UNK func_002625E0(void *, f32);
M2C_UNK func_002626FC(void *, f32);
void func_00262914(void *, f32);
void func_00262C24(void *, f32);
void func_00262EBC(void *, f32);
int func_00266EB8(void);
s32 func_00267F8C(void *, void *);
void func_0035AB88(void *, const void *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00441F40(void *);
void *func_00441F70();
s128 func_0044BD3C(f32, f32, f32, f32);
extern M2C_UNK D_006EC198;
extern M2C_UNK D_006EC378;
extern M2C_UNK D_006EC388;
extern M2C_UNK D_006EC390;

/* matching device: reduce the packed comparison to a 32-bit flag. */
static inline s32 same(s128 rs, s128 rt)
{
    m2c_ee_v4si eq = __builtin_mips5900_pceqw((m2c_ee_v4si)rs, (m2c_ee_v4si)rt);
    s32 equal;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(eq));
    return equal;
}

void func_002616F0(void *self, f32 time)
{
    /* The 64-byte matrix, temporary names and matrix products share this buffer. */
    u8 scratch[0x150] __attribute__((aligned(16)));
    f32 cosine;
    f32 sine;
    s128 *firstMatrix;
    s128 *otherMatrix;
    s128 row0;
    s128 row2;
    s128 row1;
    s128 row3;
    s32 firstBase;
    s32 otherBase;
    s32 sameName;
    s32 sameOwner;
    void *other;
    void *main;
    void *firstTable;
    void *name;
    void *otherTable;

    func_0023C898(M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC), time);
    func_00441F40(scratch);
    if (func_00260000(self + 0x70, scratch, 0, time) != 0) {
        func_00267F8C(M2C_FIELD(self, void **, 0x40), scratch);
        if (M2C_FIELD(self, void **, 0x44) != NULL) {
            firstBase = func_0023CE90(M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC));
            firstTable = M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC);
            func_0035AB88(scratch + 0x40, &D_006EC378);
            firstMatrix = (void *)firstBase + (func_0023C194(firstTable, scratch + 0x40, 0) << 6);
            func_00441F40(scratch + 0x60);
            func_00441F70(scratch + 0x60, scratch, firstMatrix);
            M2C_FIELD(scratch, s128 *, 0x0) = M2C_FIELD(scratch, s128 *, 0x60);
            M2C_FIELD(scratch, s128 *, 0x10) = M2C_FIELD(scratch, s128 *, 0x70);
            M2C_FIELD(scratch, s128 *, 0x20) = M2C_FIELD(scratch, s128 *, 0x80);
            M2C_FIELD(scratch, s128 *, 0x30) = M2C_FIELD(scratch, s128 *, 0x90);
            name = (void *)func_00266EB8();
            func_0035AB88(scratch + 0x40, &D_006EC388);
            sameName = 0;
            if (same((s128) M2C_FIELD(name, s128 *, 0), M2C_FIELD(scratch, s128 *, 0x40)) != 0) {
                sameName = same((s128) M2C_FIELD(name, s128 *, 0x10), M2C_FIELD(scratch, s128 *, 0x50)) != 0;
            }
            /* matching device: keep the name result out of the return register. */
            __asm__("" : : : "v0");
            if (sameName & 0xFF) {
                func_0035AB88(scratch + 0xA0, &D_006EC198);
                sameOwner = 0;
                if (same((s128) M2C_FIELD(self, s128 *, 0x20), M2C_FIELD(scratch, s128 *, 0xA0)) != 0) {
                    sameOwner = same((s128) M2C_FIELD(self, s128 *, 0x30), M2C_FIELD(scratch, s128 *, 0xB0)) != 0;
                }
                if (sameOwner & 0xFF) {
                    f32 angle = -0.43633217f;
                    f32 zero = 0.0f;
                    f32 one = 1.0f;
                    s128 lo, hi;
                    func_00441F40(scratch + 0x100);
                    sine = func_0036DA14(angle);
                    cosine = func_0036DBF4(angle);
                    lo = m2c_ee_ppacw_bits(zero, cosine);
                    hi = m2c_ee_ppacw_bits(zero, -sine);
                    row0 = m2c_ee_ppacw(hi, lo);
                    row1 = func_0044BD3C(zero, one, zero, zero);
                    row2 = func_0044BD3C(sine, zero, cosine, zero);
                    row3 = func_0044BD3C(zero, zero, zero, one);
                    M2C_FIELD(scratch, s128 *, 0x130) = row3;
                    M2C_FIELD(scratch, s128 *, 0xF0) = row3;
                    M2C_FIELD(scratch, s128 *, 0x100) = row0;
                    M2C_FIELD(scratch, s128 *, 0x110) = row1;
                    M2C_FIELD(scratch, s128 *, 0x120) = row2;
                    M2C_FIELD(scratch, s128 *, 0xC0) = row0;
                    M2C_FIELD(scratch, s128 *, 0xD0) = row1;
                    M2C_FIELD(scratch, s128 *, 0xE0) = row2;
                    void *rotation = scratch + 0xC0;
                    func_00441F40(scratch + 0x60);
                    func_00441F70(scratch + 0x60, scratch, rotation);
                    M2C_FIELD(scratch, s128 *, 0x0) = M2C_FIELD(scratch, s128 *, 0x60);
                    M2C_FIELD(scratch, s128 *, 0x10) = M2C_FIELD(scratch, s128 *, 0x70);
                    M2C_FIELD(scratch, s128 *, 0x20) = M2C_FIELD(scratch, s128 *, 0x80);
                    M2C_FIELD(scratch, s128 *, 0x30) = M2C_FIELD(scratch, s128 *, 0x90);
                }
            }
            func_00267F8C(M2C_FIELD(self, void **, 0x44), scratch);
        } else if (M2C_FIELD(self, void **, 0x48) != NULL) {
            otherBase = func_0023CE90(M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC));
            otherTable = M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC);
            func_0035AB88(scratch + 0xA0, &D_006EC390);
            otherMatrix = (void *)otherBase + (func_0023C194(otherTable, scratch + 0xA0, 0) << 6);
            func_00441F40(scratch + 0x100);
            func_00441F70(scratch + 0x100, scratch, otherMatrix);
            M2C_FIELD(scratch, s128 *, 0x0) = M2C_FIELD(scratch, s128 *, 0x100);
            M2C_FIELD(scratch, s128 *, 0x10) = M2C_FIELD(scratch, s128 *, 0x110);
            M2C_FIELD(scratch, s128 *, 0x20) = M2C_FIELD(scratch, s128 *, 0x120);
            M2C_FIELD(scratch, s128 *, 0x30) = M2C_FIELD(scratch, s128 *, 0x130);
            func_00267F8C(M2C_FIELD(self, void **, 0x48), scratch);
            other = M2C_FIELD(M2C_FIELD(self, void **, 0x48), void **, 0xFC);
            if (M2C_FIELD(other, s32 *, 0x140) != 0) {
                func_0023CF94(other);
            }
        }
    }
    if (func_002601BC(self + 0xA0, scratch + 0x140, time) != 0) {
        M2C_FIELD(M2C_FIELD(self, void **, 0x40), s8 *, 0x30) = (s8) (M2C_FIELD(scratch, s32 *, 0x140) != 0);
    }
    if (M2C_FIELD(self, u8 *, 0xAC) != 0) {
        func_002625E0(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xAD) != 0) {
        func_0026202C(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xAF) != 0) {
        func_002625D4(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xAE) != 0) {
        func_00262370(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xB0) != 0) {
        func_002626FC(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xB1) != 0) {
        func_00262914(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xB2) != 0) {
        func_00262C24(self, time);
    }
    if (M2C_FIELD(self, u8 *, 0xB3) != 0) {
        func_00262EBC(self, time);
    }
    main = M2C_FIELD(M2C_FIELD(self, void **, 0x40), void **, 0xFC);
    if (M2C_FIELD(main, s32 *, 0x140) != 0) {
        func_0023CF94(main);
    }
    if (M2C_FIELD(self, u8 *, 0xA4) != 0) {
        func_00261B90(self);
    }
    if (M2C_FIELD(self, u8 *, 0xA5) != 0) {
        func_00261D00(self);
    }
}
