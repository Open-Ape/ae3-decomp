#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } StateCopy;

void func_0032143C(void *, s32);
extern s32 D_006B2970;
extern s32 D_006B2990;
extern s128 D_0070D230;
extern const StateCopy D_0070D240;

/* The first of the counters cleared below; the Japanese object is 12 bytes shorter in front of it. */
#ifdef VERSION_SCPS_15096
#define COUNTERS 0x64
#else
#define COUNTERS 0x70
#endif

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
#ifdef VERSION_SCPS_15096
    M2C_FIELD(self, s32 *, 0x54) = 0;
#endif
    M2C_FIELD(self, s32 *, COUNTERS) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x4) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x8) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x10) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x14) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x18) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x1C) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x20) = 0;
    M2C_FIELD(self, s32 *, COUNTERS + 0x24) = 0;
    func_0032143C(self + COUNTERS + 0x2C, 0x65);
    M2C_FIELD(self, void **, COUNTERS + 0x38) = self;
    M2C_FIELD(self, s32 **, COUNTERS + 0x2C) = &D_006B2990;
}
