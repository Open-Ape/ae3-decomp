#include "common.h"
#include "m2c_macros.h"

void *func_00101584();                       /* extern */
M2C_UNK func_001015D0();                         /* extern */
M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_001043E8();    /* extern */
M2C_UNK func_00108930();                      /* extern */
M2C_UNK func_0010A068();                         /* extern */
M2C_UNK func_0010C83C();                      /* extern */
M2C_UNK func_0010D608();                      /* extern */
M2C_UNK func_0010DF0C();                         /* extern */
s32 func_0010F760();                             /* extern */
s32 func_0010F894();                             /* extern */
M2C_UNK func_00111C04();                            /* extern */
M2C_UNK func_0015DB9C();                         /* extern */
void *func_0020B130();                           /* extern */
M2C_UNK func_0020B350();              /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0020B3F4();                    /* extern */
s32 func_0020B470();                             /* extern */
M2C_UNK func_0020B628();                            /* extern */
M2C_UNK func_002762BC();                /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void *func_0041B800();                       /* extern */
s32 dpsub();                    /* extern */
s32 dpcmp();                         /* extern */
M2C_UNK sprintf();   /* extern */
M2C_UNK strcpy();              /* extern */
s32 __fixunsdfdi();                        /* extern */
void *func_0044E280();                           /* extern */
void func_0044E4E8();                 /* static */
void func_0044F140();                 /* static */
extern s32 D_00630284;
extern M2C_UNK D_00630288;
extern s32 D_006302D4;
extern M2C_UNK *D_006A2E40;
extern u32 D_006A2E44;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A2ED0;
extern M2C_UNK D_006A31E0;
extern M2C_UNK D_006A31E8;
extern M2C_UNK D_006A3248;
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A32C0;
extern M2C_UNK D_006A3300;
extern M2C_UNK D_006A3468;
extern M2C_UNK D_006A34E0;
extern M2C_UNK D_006A34F0;
extern M2C_UNK D_006A35A8;
extern M2C_UNK D_006A35D8;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A3728;
extern M2C_UNK D_006A3818;
extern M2C_UNK D_006A3878;
extern M2C_UNK D_006A3A88;
extern M2C_UNK D_006A3AB8;
extern M2C_UNK D_006A3AE8;
extern M2C_UNK D_006A3B18;
extern s32 D_006A3B40;
extern M2C_UNK D_006A3B80;
extern M2C_UNK D_006A3BA8;
extern M2C_UNK D_006A3BD0;
extern M2C_UNK D_006A3BF8;
extern M2C_UNK D_006A3C20;
extern M2C_UNK D_006A3C78;
extern M2C_UNK D_006A3CA0;
extern M2C_UNK D_006A3CC8;
extern M2C_UNK D_006A3CF0;
extern M2C_UNK D_006A3D18;
extern M2C_UNK D_006A3D48;
extern M2C_UNK D_006A3D70;
extern M2C_UNK D_006B9220;
extern M2C_UNK D_006BA018;
extern M2C_UNK D_006BA020;
extern M2C_UNK D_006BA038;
extern M2C_UNK D_006BA1B8;
extern M2C_UNK D_006BA240;
extern M2C_UNK D_006BA358;
extern M2C_UNK D_006BA3A8;
extern M2C_UNK D_006BA3C0;
extern M2C_UNK D_00771288;

void func_004454B4(void *arg0) {
    u8 sp[0x20];
#ifdef VERSION_SCPS_15096
    func_0010DF0C(arg0 + 0x94);
    func_001043E8(arg0, 0x12, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
#else
    func_0010DF0C(arg0 + 0xA4);
    func_001043E8(arg0 + 0x10, 0x12, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xF0), 0xD);
#endif
    func_0035AB88(sp, &D_006B9220);
    func_00108930(sp);
}
