#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BB944();                  /* extern */
M2C_UNK func_001F0268();                  /* extern */
M2C_UNK func_0035B740();                  /* extern */
M2C_UNK func_00361E64();                            /* extern */
M2C_UNK func_00362840();                            /* extern */
M2C_UNK func_003628D8();                            /* extern */
M2C_UNK func_00362ADC();                            /* extern */
M2C_UNK func_003634C0();                            /* extern */
M2C_UNK func_003634D8();                            /* extern */
M2C_UNK func_0036439C();                            /* extern */
M2C_UNK func_0036470C();                            /* extern */
M2C_UNK func_00366708();                            /* extern */
M2C_UNK func_00367FC4();                  /* extern */
M2C_UNK func_00368008();                            /* extern */
M2C_UNK func_00368040();                            /* extern */
M2C_UNK func_003696C0();                  /* extern */
M2C_UNK func_0036A7BC();                  /* extern */
M2C_UNK func_0036EDE8();                      /* extern */
M2C_UNK **func_003704E8();                       /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004C599C();                  /* extern */
M2C_UNK func_004C59CC();    /* extern */
extern M2C_UNK **D_00697D4C;
extern M2C_UNK **D_00697F10;
extern void *D_00697F2C;
extern void *D_00697F30;
extern M2C_UNK **D_006981A8;
extern M2C_UNK **D_006981D0;
extern M2C_UNK **D_006981D8;

void func_0035FE78(void) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s0_4;
    M2C_UNK **temp_s0_5;
    M2C_UNK **temp_s1;

    temp_s0 = D_006981D0;
    if (temp_s0 != NULL) {
        func_003696C0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_006981D0 = NULL;
    temp_s0_2 = D_006981D8;
    if (temp_s0_2 != NULL) {
        func_0036A7BC(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    D_006981D8 = NULL;
    temp_s0_3 = D_006981A8;
    if (temp_s0_3 != NULL) {
        func_00367FC4(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    D_006981A8 = NULL;
    if (func_0037052C(M2C_FIELD(D_00697F10, s32 *, 0xC)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(D_00697F10, s32 *, 0xC)));
    }
    temp_s1 = D_00697F10;
    if (temp_s1 != NULL) {
        temp_s0_4 = M2C_FIELD(temp_s1, M2C_UNK ***, 0x18);
        if (temp_s0_4 != NULL) {
            func_001BB944(temp_s0_4);
            func_0041A3B0(temp_s0_4);
            M2C_FIELD(temp_s1, s32 *, 0x18) = 0;
        }
        {s32 e = M2C_FIELD(temp_s1, s32 *, 0); func_004C59CC(e, M2C_FIELD(temp_s1, s32 *, 4), 0);}
        func_004C599C(temp_s1);
        func_0041A3B0(temp_s1);
    }
    D_00697F10 = NULL;
    if (D_00697F30 != NULL) {
        func_0036EDE8(D_00697F30);
        D_00697F30 = NULL;
    }
    if (D_00697F2C != NULL) {
        func_0036EDE8(D_00697F2C);
        D_00697F2C = NULL;
    }
    func_003628D8();
    func_003634D8();
    func_00362ADC();
    func_003634C0();
    func_00366708();
#ifndef VERSION_SCPS_15096
    func_00368040();
#endif
    func_00362840();
    func_0036470C();
    func_00361E64();
    func_0036439C();
    func_00368008();
#ifndef VERSION_SCPS_15096
    temp_s0_5 = D_00697D4C;
    if (temp_s0_5 != NULL) {
        func_0035B740(temp_s0_5);
        func_0041A3B0(temp_s0_5);
    }
    D_00697D4C = NULL;
#endif
}
