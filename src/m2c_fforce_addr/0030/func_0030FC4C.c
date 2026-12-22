/* matching device: -fforce-addr for retail instruction order */
#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);                             /* extern */
void func_00165220();
void func_0020B3B8();
M2C_UNK func_00275C90(void *);                      /* extern */
void func_003122E0();
void func_003154D8();
void func_00316750();
void func_0044BEC8();
void func_005637CC();
void func_00563C40();
void func_00563C90();

void func_0030FC4C(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 0x34);
    if (temp_s0 != NULL) {
        func_003154D8(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x24);
    if (temp_s0_2 != NULL) {
        func_003122E0(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    temp_s0_3 = M2C_FIELD(arg0, void **, 0x20);
    if (temp_s0_3 != NULL) {
        func_00316750(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    _ZdlPv(M2C_FIELD(arg0, void **, 0x1C));
    _ZdlPv(M2C_FIELD(arg0, void **, 0x18));
    temp_s0_4 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_s0_4 != NULL) {
        func_00275C90(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0);
    if (temp_s1 != NULL) {
        func_00165220(temp_s1 + 0xD6);
        func_00165220(temp_s1 + 0xDA);
#ifdef VERSION_SCPS_15096
        func_0044BEC8(temp_s1 + 0xE0);
#else
        func_0044BEC8(temp_s1 + 0xF0);
        func_005637CC(temp_s1 + 0xE0);
#endif
        func_0020B3B8(temp_s1 + 0x70);
        func_00563C90(M2C_FIELD(temp_s1, s32 *, 0x10), M2C_FIELD(temp_s1, s32 *, 0x14), 0);
        func_00563C40(temp_s1 + 0x10);
        _ZdlPv(temp_s1);
    }
}
