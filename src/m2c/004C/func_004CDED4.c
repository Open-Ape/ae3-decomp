#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
M2C_UNK func_001015D0(M2C_UNK *);                   /* extern */
s32 func_001CA5EC();                                /* extern */
M2C_UNK func_001E262C(s32);                         /* extern */
M2C_UNK func_001F064C(s32);                         /* extern */
s32 func_00246F88(s32, s32);                        /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
void *func_0044E420(M2C_UNK);                       /* extern */
M2C_UNK func_0049C148(void **);                     /* extern */
M2C_UNK func_004C5B1C(s32 *, s32 *);                /* extern */
M2C_UNK func_004C614C(s32 *, s32 *);                /* extern */
M2C_UNK func_004C64C0(s32);                         /* extern */
M2C_UNK func_004C65CC(s32 *, s32 *);                /* extern */
void *func_004C6F18(void *, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_004C7480(s32);                         /* extern */
M2C_UNK func_004C99FC(s32 *, s32 *);                /* extern */
M2C_UNK func_004C9B58(s32 *, s32 *);                /* extern */
M2C_UNK func_004C9CB4(s32 *, s32 *);                /* extern */
M2C_UNK func_004CA020(s32 *, s32 *);                /* extern */
s32 func_004CDE24(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_004CE3C0(void *, M2C_UNK);             /* extern */
M2C_UNK func_00626C68(s32 *);                       /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */
M2C_UNK func_00626FB0(s32, void *);                 /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */
M2C_UNK func_00627FC0(void *, void *);              /* extern */
void func_004C6920(u32 arg1, u32 arg2);             /* static */
void func_004C83B4(u32 arg1, u32 arg2);             /* static */
s32 *func_004C8CD0(s32 *arg0);                      /* static */
void func_004C98D8(void *arg1, M2C_UNK);            /* static */
void func_004CC1DC(void *arg1, M2C_UNK);            /* static */
void func_004CC1FC(void **arg0);                    /* static */
void func_004CC21C(void *arg0);                     /* static */
void func_004CC3E4(s32 arg0, void *arg1);           /* static */
void func_004CC614(s32 arg0, void *arg1);           /* static */
void func_004CC674(void *arg1, M2C_UNK);            /* static */
void func_004CD2A4(s32 arg0, void *arg1);           /* static */
void func_004CD364(void *arg1, M2C_UNK);            /* static */
void func_004CE128(void *arg0);                     /* static */
void func_004CE258(s32 arg0, void *arg1);           /* static */
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006AD618;
extern M2C_UNK D_006AD648;
extern M2C_UNK D_006DC138;
extern M2C_UNK D_006DC168;
/*
Decompilation failure in function func_004C6BF8:
Cannot find branch target .L004C6BE4
*/
/*
Decompilation failure in function func_004CC5A4:
Cannot find branch target .L004CC590
*/
/*
Decompilation failure in function func_004CE074:
Cannot find branch target .L004CE060
*/

#ifdef VERSION_SCPS_15096
/* The size is fixed here; later versions take it as an argument. */
void func_004CDED4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD648;
    M2C_FIELD(arg0, s32 *, 8) = 0x4B000;
    M2C_FIELD(arg0, s32 *, 0xC) = func_0036EDAC(0x4B000, &D_006DC168, &D_006DC138);
}
#else
void func_004CDED4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD648;
    M2C_FIELD(arg0, s32 *, 0xC) = func_0036EDAC(arg1, &D_006DC168, &D_006DC138);
}
#endif
