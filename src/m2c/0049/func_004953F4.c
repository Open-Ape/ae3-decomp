#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_00105378(void *);
void func_00105380(void *);
s32 func_001058B4(s32);
void func_00106094(u128, u8);
s32 func_00106610(s32, s32, f32);
/* The subtraction after the call uses its signed result. */
s32 func_00106668(s128, s128, s32);
void func_00107B3C(void *, const char *, const char *);
void func_00107FC0(void *);
s128 func_00108830(void);
void func_00108990(M2C_UNK *, f32);
void func_0010BC58(void);
void func_0010BCD0(void);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(u8 *, const char *);
void func_00207F90(s32);
void func_0026CE64(f32);
extern M2C_UNK D_006C2F60, D_006C3CE0;
extern const char D_006C2FD0[], D_006C31D8[], D_006C3CC0[], D_006C3CD0[];

/* The state, child and position roles are inferred from the calls and field offsets. */
void func_004953F4(void *self)
{
    f32 limit;
    s128 position, pair;
    s32 choiceOffset;
    u32 state;
    void *part;
    void *child;

    state = -1U;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, u32 *, 0x60);
    }
    switch (state) {
    case 0:
        part = self + 0x3240;
        func_0026CE64(0.05f);
        func_00105380(part);
        func_00207F90((s32)part);
        func_0010BCD0();
        child = _Znwj(0xF0);
        func_00107B3C(child, D_006C3CC0, D_006C3CD0);
        M2C_FIELD(self, void **, 0x140) = child;
        func_001043E8(M2C_FIELD(self, void **, 0x13C), 2, 1);
        func_0010CD64(self + 0x2270, 2.0f);
        func_00104470(self, 1);
        func_00108990(&D_006C3CE0, 0.0f);
        M2C_FIELD(self, f32 *, 0x6C) = 0.05f;
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006C31D8);
        func_001043E8(M2C_FIELD(self, void **, 0x138), 2, 1);
        func_0010CD14(self + 0x2370);
        M2C_FIELD(self, _Bool *, 0x160) = 1;
        func_0010CD9C(self + 0x720);
        position = func_00108830();
        /* matching device: pair X with a scalar zero before copying the upper doubleword. */
        asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(position));
        func_00106094(m2c_ee_pcpyld(m2c_ee_pcpyud(position, position), pair), 0);
        break;
    case 1:
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.45f;
        break;
    case 2:
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.5f;
        break;
    case 3:
        func_00104470(self, 1);
        func_0010CD14(self + 0xB80);
        func_0010CD14(self + 0x16F0);
        M2C_FIELD(self, f32 *, 0x6C) = 0.2f;
        break;
    case 4:
        if (M2C_FIELD(M2C_FIELD(self, void **, 0x140), u8 *, 0xD4) != 0) {
            func_00104470(self, 1);
            func_00107FC0(M2C_FIELD(self, void **, 0x140));
            func_00105378(self + 0x3240);
            func_0010BC58();
            f32 offset = M2C_FIELD(self, f32 *, 0x194);
            limit = M2C_FIELD(self, f32 *, 0x2678) - offset;
            if (!(M2C_FIELD(self, f32 *, 0x2674) < limit)) {
                M2C_FIELD(self, f32 *, 0x2674) = limit;
            }
            func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006C2FD0);
            func_00108990(&D_006C2F60, 2.0f);
            M2C_FIELD(self, const char **, 0x74) = 0;
            M2C_FIELD(self, _Bool *, 0x78) = 1U;
            func_0010CD64(self + 0x2570, 1.7f);
        }
        break;
    case 5:
        func_001043E8(M2C_FIELD(self, void **, 0x13C), 1, 1);
        choiceOffset = 2 - func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0);
        s32 index = func_001058B4((func_00106610(0, 3, M2C_FIELD(self, f32 *, 0x2674) /
                                                      M2C_FIELD(self, f32 *, 0x267C)) * 3) + choiceOffset);
        s32 choices[] = {5, 6, 7, 2, 3, 4};
        func_001043E8(self, choices[index], 1);
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        if (M2C_FIELD(self, f32 *, 0x14C) >= M2C_FIELD(self, f32 *, 0x1A8)) {
            func_001043E8(self, 7, 1);
        }
        break;
    }
}
