#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010EFE0(u8 *, const char *);
void func_00462C7C(void **, s32);
extern const char D_006BCFB0[];

void func_00467740(void *self)
{
    s32 state = -1;
    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        state = M2C_FIELD(self, s32 *, 0x60);

    switch (state) {
    case 0: goto start;
    case 1: goto advance;
    default: return;
    }

start:
    func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BCFB0);
    func_00104470(self, 1);
    M2C_FIELD(self, u8 *, 0x78) = 1;
    M2C_FIELD(self, s32 *, 0x74) = 0;
    func_001043E8(M2C_FIELD(self, void **, 0x404), 1, 1);
    func_00462C7C(self, 0);
    M2C_FIELD(self, s8 *, 0x14D) = 1;
    return;

advance:
    func_001043E8(self, 1, 1);
}
