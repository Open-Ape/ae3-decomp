#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } StateCopy;

void func_0032143C(void *, s32);
extern s32 D_006B2970;
extern s32 D_006B2990;
extern s128 D_0070D230;
extern const StateCopy D_0070D240;

void func_00593C60(void *self, void *owner)
{
    M2C_FIELD(self, s128 *, 0x10) = D_0070D230;
    M2C_FIELD(self, s32 *, 0x20) = M2C_FIELD(owner, s32 *, 4);
    M2C_FIELD(self, s32 **, 0) = &D_006B2970;
    M2C_FIELD(self, void **, 0x2C) = owner;
    M2C_FIELD(self, s32 *, 0x24) = 0;
    M2C_FIELD(self, _Bool *, 0x28) = 0;
    M2C_FIELD(self, StateCopy *, 0x30) = D_0070D240;
    M2C_FIELD(self, _Bool *, 0x29) = 0;
    M2C_FIELD(self, _Bool *, 0x2A) = 0;
    M2C_FIELD(self, s32 *, 0x70) = 0;
    M2C_FIELD(self, s32 *, 0x74) = 0;
    M2C_FIELD(self, s32 *, 0x78) = 0;
    M2C_FIELD(self, s32 *, 0x80) = 0;
    M2C_FIELD(self, s32 *, 0x84) = 0;
    M2C_FIELD(self, s32 *, 0x88) = 0;
    M2C_FIELD(self, s32 *, 0x8C) = 0;
    M2C_FIELD(self, s32 *, 0x90) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    func_0032143C(self + 0x9C, 0x65);
    M2C_FIELD(self, void **, 0xA8) = self;
    M2C_FIELD(self, s32 **, 0x9C) = &D_006B2990;
}
