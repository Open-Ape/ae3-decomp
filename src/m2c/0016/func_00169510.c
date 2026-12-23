#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK func_0016D84C(void *, void *);
void Octaword_fromText(void *, const char *);
extern M2C_UNK D_006A6018;
extern M2C_UNK D_006A6030;
extern const char D_006CDE88[];

void *func_00169510(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0x50);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006A6030;
    Octaword_fromText(temp_v0 + 0x10, D_006CDE88);
    M2C_FIELD(temp_v0, s8 *, 0x34) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x35) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    func_0016D84C(temp_v0, arg0);
    M2C_FIELD(temp_v0, void **, 0x40) = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
    {
        M2C_UNK *table = &D_006A6018;
        /* matching device: place the zero store before installing the final table. */
        __asm__("" : "+r"(table));
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = table;
    }
    M2C_FIELD(temp_v0, s32 *, 0x3C) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
    return temp_v0;
}
