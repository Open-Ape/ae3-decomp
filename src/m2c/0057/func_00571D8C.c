#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00220A78();                  /* extern */
void **func_0030D0DC();                          /* extern */
void *func_0030E188(void *, void *);                     /* extern */
M2C_UNK func_0030FC4C();                  /* extern */
M2C_UNK func_00311318();                /* extern */
s32 func_003126E8();                             /* extern */
s32 func_00312760();                   /* extern */
M2C_UNK func_0031495C();                      /* extern */
M2C_UNK func_00314A9C();                      /* extern */
M2C_UNK func_00314AE0();                 /* extern */
s32 func_00314B14();                          /* extern */
M2C_UNK func_0031508C();                      /* extern */
M2C_UNK func_0031522C();                         /* extern */
M2C_UNK func_00315BAC();                      /* extern */
M2C_UNK func_00315C40();                      /* extern */
M2C_UNK func_00315C78();         /* extern */
s32 func_00315DF0();                          /* extern */
s32 func_00316174(); /* extern */
s32 func_003161B8();       /* extern */
s32 func_003167BC();                             /* extern */
M2C_UNK func_0036C1F8();                            /* extern */
M2C_UNK func_0036C308();                      /* extern */
s32 func_0036F508();        /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_00571E10();    /* extern */
M2C_UNK func_00572E28();                    /* extern */
M2C_UNK func_00572E48();                    /* extern */
M2C_UNK func_00572E68();                    /* extern */
M2C_UNK func_0057BCB8();                            /* extern */
M2C_UNK func_00572DD0();           /* static */
M2C_UNK func_00572DF4();           /* static */
M2C_UNK func_00572E18();           /* static */
extern M2C_UNK D_00649910;
extern s32 D_00696C88;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1400;
extern M2C_UNK D_006B1420;
extern M2C_UNK D_006B1498;
extern M2C_UNK D_006B1500;
extern M2C_UNK D_006B1520;
extern M2C_UNK D_006B1558;
extern M2C_UNK D_006B1580;
extern M2C_UNK D_006B15A0;
extern M2C_UNK D_006B15C0;
extern M2C_UNK D_006B15E0;
extern M2C_UNK D_006B1600;
extern M2C_UNK D_006B1620;
extern M2C_UNK D_006B1640;
extern M2C_UNK D_006B1660;
extern M2C_UNK D_006B1680;
extern M2C_UNK D_006B16A0;
extern M2C_UNK D_006B1700;
extern M2C_UNK D_006B1720;
extern M2C_UNK D_006B1740;
extern M2C_UNK D_006B1760;
extern M2C_UNK D_006B17A0;
extern M2C_UNK D_006B17C0;
extern M2C_UNK D_006B1800;
extern M2C_UNK D_006B1820;
extern M2C_UNK D_006B1860;
extern M2C_UNK D_006B18A0;
extern M2C_UNK D_006B18C0;
extern M2C_UNK D_006B18E0;
extern M2C_UNK D_00707F10;
extern M2C_UNK D_007081D8;
extern M2C_UNK D_007086B8;
/*
Decompilation failure in function func_00572DD0:
Cannot find branch target .L00572DBC
*/
/*
Decompilation failure in function func_00572DF4:
Cannot find branch target .L00572DE0
*/
/*
Decompilation failure in function func_00572E18:
Cannot find branch target .L00572E04
*/

void func_00571D8C(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1498;
    if (M2C_FIELD(arg0, M2C_UNK ***, 0x60) != NULL) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x64);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x60);
        if (temp_s0 != NULL) {
            func_0030FC4C(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
