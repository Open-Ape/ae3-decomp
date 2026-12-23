#include "common.h"
#include "m2c_macros.h"
void func_0037D6B8();
s32 func_00525358();
void func_0052549C();
void func_005DF1FC();
s32 func_005DFCE0();
void func_005DFD50();
extern s32 Entity_vtable;
extern s32 HeroSwitchEntity_vtable;

void HeroSwitchEntity_destruct(void *arg0)
{
    s32 temp_t7;
    s32 temp_t7_2;

    M2C_FIELD(arg0, s32 **, 0) = &HeroSwitchEntity_vtable;
    func_005DFCE0(M2C_FIELD(arg0, s32 *, 0xCC), M2C_FIELD(arg0, s32 *, 0xD0), 0);
    func_00525358(M2C_FIELD(arg0, s32 *, 0xD8), M2C_FIELD(arg0, s32 *, 0xDC), 0);
    func_005DF1FC(arg0 + 0xF4);
    func_0037D6B8(arg0 + 0xEC);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xD8);
    func_0052549C(temp_t7, (s32)(M2C_FIELD(arg0, s32 *, 0xE0) - temp_t7) >> 2);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0xCC);
    func_005DFD50(temp_t7_2, (s32)(M2C_FIELD(arg0, s32 *, 0xD4) - temp_t7_2) >> 2);
    M2C_FIELD(arg0, s32 **, 0) = &Entity_vtable;
}
