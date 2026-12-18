#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
void func_0010EFE0(u8 *, const char *);
void func_0010CD14(void **);
extern const char D_006BFDC0[];

void func_0047BE60(void *self) {
    s32 state = -1;

    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 2:
        return;
    case 0: {
        void *member = self + 0x2D70;
        func_0010A744(member, 0);
        func_0010A73C(member, 0);
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BFDC0);
        func_0010CD14(self + 0x10A0);
        func_00104470(self, 1);
        M2C_FIELD(self, u8 *, 0x78) = 1;
        M2C_FIELD(self, s32 *, 0x74) = 0;
        return;
    }
    case 1:
        func_001043E8(self, 9, 1);
        return;
    }
}
