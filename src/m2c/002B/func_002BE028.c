#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001656DC(M2C_UNK);                     /* extern */
M2C_UNK func_002082CC(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0020AE70(M2C_UNK **, M2C_UNK *, M2C_UNK, s32); /* extern */
M2C_UNK func_00254FF0(void **);                     /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0027242C(s32, void *, M2C_UNK *);      /* extern */
M2C_UNK func_0027F7FC(s32, M2C_UNK);                /* extern */
M2C_UNK func_002C3C68(s8 *, s32);                   /* extern */
M2C_UNK func_002C3D24(s8 *);                        /* extern */
M2C_UNK func_002C3D58(s8 *);                        /* extern */
M2C_UNK func_002C3DB8(s8 *);                        /* extern */
M2C_UNK func_002C3E4C(s8 *);                        /* extern */
M2C_UNK func_002C4254(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_002C6108();                            /* extern */
M2C_UNK func_002C9E94(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_002D27E8(void *);                      /* extern */
M2C_UNK func_002EA63C(M2C_UNK);                     /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
u32 func_0036F444(M2C_UNK *);                       /* extern */
M2C_UNK func_003713F8(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00371424(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_0038D9CC(M2C_UNK);                     /* extern */
M2C_UNK func_0038DA38(s32, s32, M2C_UNK);           /* extern */
s32 func_0038E4BC(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0041A3B0(void **);                     /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK strcpy(M2C_UNK *, s32);              /* extern */
M2C_UNK func_004D998C(M2C_UNK **, M2C_UNK);         /* extern */
void *func_0054286C(void *, s32);                   /* extern */
M2C_UNK func_005428BC(void *, s32, s32);            /* extern */
M2C_UNK func_00543A98(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_00543B8C(s32, M2C_UNK, s32, s32);      /* extern */
M2C_UNK func_0054434C(M2C_UNK **, s32, s32, s32);   /* extern */
M2C_UNK func_00548724(M2C_UNK **, s32);             /* extern */
M2C_UNK func_0054C6B0(M2C_UNK **, s32, s32, s32);   /* extern */
extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00649D60;
extern void *D_00692720;
extern s32 D_006931C8;
extern M2C_UNK **D_006931D0;
extern M2C_UNK D_006931D8;
extern M2C_UNK D_006931F8;
extern M2C_UNK **D_006939C8;
extern void *D_006939CC;
extern void *D_00693A18;
extern void *D_00693A1C;
extern s8 D_00693A28;
extern M2C_UNK **D_00693A58;
extern s32 D_00693A60;
extern s32 D_00693A64;
extern s32 D_00693A68;
extern s32 D_00693A70;
extern s32 D_00693A74;
extern s32 D_00693A78;
extern void *D_00693C84;
extern void *D_00693C88;
extern void *D_00693CA8;
extern s32 D_00693CB0;
extern s32 D_00693CB4;
extern s32 D_00693CB8;
extern s32 D_00693CC0;
extern s32 D_00693CC4;
extern s32 D_00693CC8;
extern void *D_00693CCC;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006B03B8;
extern M2C_UNK D_006B0410;
extern M2C_UNK D_006B0430;
extern M2C_UNK D_006B04A0;
extern M2C_UNK D_006B0610;
extern M2C_UNK D_006B0648;
extern M2C_UNK D_006F94D8;
extern M2C_UNK D_006F9C18;
extern M2C_UNK D_006F9C28;
extern M2C_UNK D_006F9C38;
extern M2C_UNK D_006F9D08;
extern M2C_UNK D_006F9D10;
extern M2C_UNK D_006F9D18;
extern M2C_UNK D_006FA170;
extern M2C_UNK D_006FA180;
extern M2C_UNK D_006FA190;
extern M2C_UNK D_006FA1A0;
extern M2C_UNK D_006FA1B0;
extern M2C_UNK D_006FA680;
extern M2C_UNK D_006FAF00;
extern M2C_UNK D_006FAF08;
extern M2C_UNK D_006FC0D0;
extern M2C_UNK D_006FC0D8;
extern M2C_UNK D_006FC0E8;
extern M2C_UNK D_006FC0F0;
extern M2C_UNK D_006FC0F8;
extern M2C_UNK D_006FCA50;
extern M2C_UNK D_006FCA60;
extern M2C_UNK D_006FCA70;

void *func_002BE028(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x18);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B0410;
    return temp_v0;
}
