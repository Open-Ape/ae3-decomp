#include "common.h"
#include "m2c_macros.h"
void func_0037D6B8();
s32 func_00525358();
void func_0052549C();
s32 func_005DFCE0();
void func_005DFD50();
void func_005E3884();
extern s32 Entity_vtable;
extern s32 InfraredRaysEntity_vtable;

void InfraredRaysEntity_destruct(void *arg0)
{
    s32 temp_t7;
    s32 temp_t7_2;

    M2C_FIELD(arg0, s32 **, 0) = &InfraredRaysEntity_vtable;
    func_005DFCE0(M2C_FIELD(arg0, s32 *, 0x16C), M2C_FIELD(arg0, s32 *, 0x170), 0);
    func_00525358(M2C_FIELD(arg0, s32 *, 0x178), M2C_FIELD(arg0, s32 *, 0x17C), 0);
    func_0037D6B8(arg0 + 0x1A8);
    func_005E3884(arg0 + 0x190);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x178);
    func_0052549C(temp_t7, (s32)(M2C_FIELD(arg0, s32 *, 0x180) - temp_t7) >> 2);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x16C);
    func_005DFD50(temp_t7_2, (s32)(M2C_FIELD(arg0, s32 *, 0x174) - temp_t7_2) >> 2);
    M2C_FIELD(arg0, s32 **, 0) = &Entity_vtable;
}
