/* matching device: -fno-strict-aliasing */
#include "common.h"
#include "m2c_macros.h"
void func_0032143C(void *, s32);
s32 func_00343800();
extern M2C_UNK D_006B33E0;
extern M2C_UNK D_006B3400;
extern s128 D_0070FD30;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_0070FD40;

/* Offset of the embedded task. The Japanese version has no counters at 0x74 and 0x78 in front of it. */
#ifdef VERSION_SCPS_15096
#define TASK 0x78
#else
#define TASK 0x80
#endif

void func_005A4430(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_0070FD30;
    M2C_FIELD(arg0, StatePair *, 0x2C) = D_0070FD40;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B33E0;

    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, _Bool *, 0x64) = 0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
#endif
    func_0032143C(arg0 + TASK, 0x12C);
    M2C_FIELD(arg0, void **, TASK + 0xC) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, TASK) = &D_006B3400;
    M2C_FIELD(arg0, s8 *, 0x65) = func_00343800(arg1);
}
