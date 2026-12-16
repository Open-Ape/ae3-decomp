/* matching device: -fno-delayed-branch */
#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B1C90;
extern const s128 D_00709BC0;
typedef struct { s32 a, b; } Pair;
extern const Pair D_00709BD0;

struct B_003245A0 {
    u8 data[0x38];
    B_003245A0(void *, s32);
};

B_003245A0::B_003245A0(void *arg1, s32 arg2) {
    M2C_FIELD(this, s8 *, 0x28) = 0;
    M2C_FIELD(this, s8 *, 0x2A) = 0;
    M2C_FIELD(this, s32 *, 0x2C) = arg2;
    M2C_FIELD(arg1, s32 *, 4) = arg2;
    M2C_FIELD(this, s8 *, 0x29) = 1;
    M2C_FIELD(this, s128 *, 0x10) = (s128) D_00709BC0;
    M2C_FIELD(this, M2C_UNK **, 0) = &D_006B1C90;
    M2C_FIELD(this, Pair *, 0x30).a = D_00709BD0.a;
    M2C_FIELD(this, Pair *, 0x30).b = D_00709BD0.b;
    M2C_FIELD(this, void **, 0x20) = arg1;
    M2C_FIELD(this, s32 *, 0x24) = 0;
}
