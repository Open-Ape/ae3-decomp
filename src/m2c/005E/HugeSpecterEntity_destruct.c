#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void func_00378B88();
void func_0037D6B8();
s32 func_005DFCE0();
void func_005DFD50();
extern s32 Entity_vtable;
extern s32 HugeSpecterEntity_vtable;

void HugeSpecterEntity_destruct(void *arg0)
{
    s32 temp_t7;
    void *temp_s0;
    void *temp_s0_2;

    M2C_FIELD(arg0, s32 **, 0) = &HugeSpecterEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x188);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x190);
    if (temp_s0_2 != NULL) {
        func_00378B88(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    func_005DFCE0(M2C_FIELD(arg0, s32 *, 0x160), M2C_FIELD(arg0, s32 *, 0x164), 0);
    func_0037D6B8(arg0 + 0x194);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x160);
    func_005DFD50(temp_t7, (s32)(M2C_FIELD(arg0, s32 *, 0x168) - temp_t7) >> 2);
    M2C_FIELD(arg0, s32 **, 0) = &Entity_vtable;
}
