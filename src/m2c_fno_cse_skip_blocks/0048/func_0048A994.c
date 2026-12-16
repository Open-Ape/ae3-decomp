/* matching device: -fno-cse-skip-blocks preserves the register choices across cases. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_00105D78(s32, s32, s32, f32);
void func_0010A73C(char *, int);
void func_0010A744(char *, int);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);

extern const char D_006C1DA0[];
extern const char D_006C1F18[];
extern const char D_006C22C0[];

void func_0048A994(void *self)
{
    f32 duration = 5.5f;
    f32 value;
    s32 state;
    void *first;
    void *second;
    u8 *item;
    char *pair;

    value = func_00105D78(M2C_FIELD(self, s32 *, 0x241C), 0, 1,
                          (f32)(s32)((M2C_FIELD(self, f32 *, 0x2390) /
                                      M2C_FIELD(self, f32 *, 0x2398)) * 100.0f));
    if (value != 0.0f) {
        duration = value;
    }
    state = -1;
    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        func_00104470(self, 1);
        pair = self + 0x23F0;
        M2C_FIELD(self, f32 *, 0x6C) = duration;
        func_0010CD14(self + 0x16C0);
        func_0010CD64(self + 0x11C0, 1.5f);
        func_0010CD14(self + 0x1EC0);
        func_0010A73C(pair, 1);
        func_0010A744(pair, 1);
        return;
    case 2:
        func_001043E8(self, 2, 1);
        return;
    case 1:
        first = M2C_FIELD(self, void **, 0x1A0);
        M2C_FIELD(M2C_FIELD(self, void **, 0xE0), _Bool *, 0x11D) = 0;
        if (M2C_FIELD(first, u8 *, 0x175)) {
            item = M2C_FIELD(first, u8 **, 0xE0);
            M2C_FIELD(item, _Bool *, 0x11D) = 0;
            func_0010EFE0(item, D_006C22C0);
            M2C_FIELD(first, s8 *, 0x190) = (s8)state;
            M2C_FIELD(first, _Bool *, 0x174) = 0;
            __asm__ volatile ("" ::: "memory"); /* matching device: keep the flag stores separate. */
            M2C_FIELD(first, _Bool *, 0x175) = 0;
        }
        second = M2C_FIELD(self, void **, 0x1A4);
        if (M2C_FIELD(second, u8 *, 0x175)) {
            item = M2C_FIELD(second, u8 **, 0xE0);
            M2C_FIELD(item, _Bool *, 0x11D) = 0;
            func_0010EFE0(item, D_006C22C0);
            M2C_FIELD(second, s8 *, 0x190) = (s8)state;
            M2C_FIELD(second, _Bool *, 0x174) = 0;
            __asm__ volatile ("" : : "r"(self)); /* matching device: keep the owner live. */
            M2C_FIELD(second, _Bool *, 0x175) = 0;
        }
        func_0010CD14(self + 0x1F40);
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006C1F18);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(self, void **, 0x1AC), u8 **, 0xE0), D_006C1F18);
        func_00104470(self, 1);
        M2C_FIELD(self, u8 *, 0x78) = (u8)state;
        M2C_FIELD(self, const char **, 0x74) = D_006C1DA0;
        return;
    }
}
