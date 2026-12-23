#include "common.h"
#include "m2c_macros.h"

#include "mmi.h"
void *_Znwj(u32);
void func_0015A63C(void *);
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
void func_0052A978(void *, void *);
extern M2C_UNK D_006AFE80;
extern M2C_UNK D_006AFEA0;
extern M2C_UNK D_006F04C8;

void *func_0029BB38(void *arg0, _Bool arg1)
{
    Name name;
    s32 var_t5;
    void *temp_v0;
    void *temp_v0_2;
    void *var_v0;

    name = Octaword_fromText((const char *)&D_006F04C8);
    var_t5 = 0;

    if (EQ128((s128) M2C_FIELD(arg0, s128 *, 0), name.lo) != 0) {
        var_t5 = EQ128((s128) M2C_FIELD(arg0, s128 *, 0x10), name.hi) != 0;
    }
    if (var_t5 & 0xFF) {
        temp_v0 = _Znwj(0x10);
        M2C_FIELD(temp_v0, s8 *, 4) = 0;
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AFE80;
        func_0015A63C(temp_v0 + 0xC);
        var_v0 = temp_v0;
    } else {
        temp_v0_2 = _Znwj(0x240);
        M2C_FIELD(temp_v0_2, s8 *, 4) = 0;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0) = &D_006AFEA0;
        func_0052A978(temp_v0_2 + 0x10, arg0);
        s128 first = (s128) M2C_FIELD(arg0, s128 *, 0);
        var_v0 = temp_v0_2;
        M2C_FIELD(temp_v0_2, s8 *, 0x230) = (s8) (arg1 & 0xFF);
        M2C_FIELD(temp_v0_2, s128 *, 0x210) = first;
        M2C_FIELD(temp_v0_2, s128 *, 0x220) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    }
    return var_v0;
}
