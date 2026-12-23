#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void func_00104470(void *, s32);
void func_00105710(void *, int, void *);
void func_00108990(M2C_UNK *, f32);
void *func_001089CC(void *);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
int func_0010F894(char *);
int getPlayer(void);
Name Octaword_fromText(const char *);
void func_00441F40(void *);
u32 func_0048BC78(void *);
u32 boss_FireBall_construct(void *, s128, s128, void *);
extern const char *D_0063162C;
extern M2C_UNK D_006C2690;
extern M2C_UNK D_006C2900;
extern const char D_006C29E8[];

void func_00489F20(u8 *self)
{
    u8 sp[0xC0] __attribute__((aligned(16)));
    const char *label;
    s32 state = -1;
    s32 same;

    func_00441F40(sp);
    if (!self[0x78] && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        state = M2C_FIELD(self, s32 *, 0x60);
    switch (state) {
    case 0:
        label = D_0063162C;
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), label);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(self, void **, 0x1AC), u8 **, 0xE0), label);
        func_00104470(self, 1);
        func_0010CD14((void **)(self + 0x1AC0));
        M2C_FIELD(self, f32 *, 0x6C) = 2.25f;
        func_0010CD64(self + 0x8C0, 1.5f);
        func_001089CC(sp + 0x40);
        M2C_FIELD(sp, Name *, 0x60) = Octaword_fromText(D_006C29E8);
        /* matching device: initialize the comparison after loading the first name half. */
        __asm__ volatile("move %0,$0" : "=r"(same) : "r"(M2C_FIELD(sp, s128 *, 0x60)));
        if (EQ128(M2C_FIELD(sp, s128 *, 0x40), M2C_FIELD(sp, s128 *, 0x60))) {
            s128 other = M2C_FIELD(sp, s128 *, 0x70);
            /* matching device: keep the second half in a register before comparing. */
            __asm__("" : "+r"(other));
            same = EQ128(M2C_FIELD(sp, s128 *, 0x50), other) != 0;
        }
        if (same & 0xFF)
            func_00108990(&D_006C2900, 0.5f);
        break;
    case 2:
        func_0048BC78(self);
        break;
    case 1:
        func_00105710(sp + 0x80, func_0010F894(M2C_FIELD(self, char **, 0xE0)), &D_006C2690);
        M2C_FIELD(sp, s128 *, 0x00) = M2C_FIELD(sp, s128 *, 0x80);
        M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x90);
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0xA0);
        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0xB0);
        boss_FireBall_construct(_Znwj(0x4F0), M2C_FIELD(sp, s128 *, 0x30),
                      M2C_FIELD(getPlayer(), s128 *, 0x30), self);
        func_0010CD14((void **)(self + 0x9A0));
        func_0010CD14((void **)(self + 0xCC0));
        func_00104470(self, 1);
        self[0x78] = (u8)state;
        M2C_FIELD(self, s32 *, 0x74) = 0;
        break;
    }
}
