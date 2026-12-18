#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010A73C(char *, int);
void func_0010A744(char *, int);
void func_0010CD14(void **);
void func_0010EFE0(u8 *, const char *);
extern const char D_006C30D0[];

void func_004948A4(void *self) {
    s32 state;
    void *component;

    state = -1;
    component = self + 0x26D0;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case -1:
        break;
    case 0:
        func_00104470(self, 1);
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006C30D0);
        /* matching device: keep the copied field in f1 while f0 loads 0.2f. */
        register f32 value asm("$f1") = M2C_FIELD(self, f32 *, 0x158);

        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        M2C_FIELD(self, f32 *, 0x8C) = value;
        M2C_FIELD(self, s32 *, 0x74) = 0;
        M2C_FIELD(self, f32 *, 0x90) = 0.2f;
        func_0010CD14(self + 0x17F0);
        func_0010A73C(component, 0);
        func_0010A744(component, 0);
        return;
    case 1:
        M2C_FIELD(self, s8 *, 0x7B) = state;
        func_001043E8(self, 5, 1);
        return;
    }
}
