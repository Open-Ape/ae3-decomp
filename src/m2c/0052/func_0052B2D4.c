#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);                         /* extern */
M2C_UNK func_001015D0(s32);                         /* extern */
M2C_UNK func_001032FC(s32);                         /* extern */
M2C_UNK func_00103310(s32);                         /* extern */
M2C_UNK func_0015A6C4(void *);                      /* extern */
M2C_UNK func_0020AF68(s32);                         /* extern */
M2C_UNK func_0020B628();                            /* extern */
M2C_UNK func_00252B8C(s32, M2C_UNK *);              /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_00281870();                                /* extern */
M2C_UNK func_002819B0(s32, void *);                 /* extern */
M2C_UNK func_00287460();                            /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_0028F1E0(M2C_UNK **);                  /* extern */
M2C_UNK func_0029AD28(M2C_UNK **);                  /* extern */
M2C_UNK func_0029AD68(M2C_UNK);                     /* extern */
M2C_UNK func_0029B120();                            /* extern */
void *func_0029BE74();                              /* extern */
void *func_0029BF40();                              /* extern */
M2C_UNK func_002B5248(void *);                      /* extern */
M2C_UNK func_002B5640(void *);                      /* extern */
M2C_UNK func_00319834(s32);                         /* extern */
M2C_UNK func_00339230(s32);                         /* extern */
M2C_UNK func_0035AB88(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0036C308();                            /* extern */
M2C_UNK func_0036D5A8();                            /* extern */
M2C_UNK func_0036D7FC(void *);                      /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036EDFC(M2C_UNK *);                   /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_00388608(void *);                      /* extern */
M2C_UNK func_0038872C(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0038A084(s32);                         /* extern */
M2C_UNK func_0038A42C(s32);                         /* extern */
M2C_UNK func_0038A93C(M2C_UNK **);                  /* extern */
M2C_UNK func_0038BE20(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_0042B21C(s32, s32, s32);               /* extern */
M2C_UNK func_0042BE90(s32, M2C_UNK *, s32);         /* extern */
s32 func_0042C44C(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0042C5A8(s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_00441F40(void *);                      /* extern */
s32 func_0044E280(M2C_UNK);                         /* extern */
M2C_UNK func_004D9A50(void *);                      /* extern */
M2C_UNK func_00524194(s32, s32);                    /* extern */
M2C_UNK func_0052434C(s32 *, s32 *);                /* extern */
M2C_UNK func_0052C958(void *);                      /* extern */
M2C_UNK func_005319A8(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_00531CFC(s32);                         /* extern */
s32 func_00531F18(s32, s32);                        /* extern */
M2C_UNK func_00626C68(s32 *);                       /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */
void func_00525430(s32 arg0, void *arg1);           /* static */
void func_005254BC(void *arg1, M2C_UNK);            /* static */
void func_0052C528(void *arg0);                     /* static */
/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline _Bool isDemo(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline _Bool isDemo(void) { return D_00647930; }
#endif
extern s32 D_006499AC;
extern M2C_UNK D_00692010;
extern u8 D_0069201C;
extern M2C_UNK D_00692030;
extern M2C_UNK D_00692078;
extern M2C_UNK D_006920C0;
extern s32 D_006923DC;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006AF980;
extern M2C_UNK D_006AF9B0;
extern M2C_UNK D_006AF9C8;
extern M2C_UNK D_006AFA08;
extern M2C_UNK D_006AFA38;
extern M2C_UNK D_006AFA68;
extern M2C_UNK D_006AFBC0;
extern M2C_UNK D_006AFC00;
extern M2C_UNK D_006AFE80;
extern M2C_UNK D_006AFEA0;
extern M2C_UNK D_006AFEC0;
extern M2C_UNK D_006AFF38;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006AFFE0;
extern M2C_UNK D_006B0038;
extern M2C_UNK D_006B0068;
extern M2C_UNK D_006B0098;
extern M2C_UNK D_006B00C8;
extern M2C_UNK D_006B00E0;
extern M2C_UNK D_006B0110;
extern M2C_UNK D_006B0130;
extern M2C_UNK D_006B01B8;
extern M2C_UNK D_006EF530;
extern M2C_UNK D_006EF550;
extern M2C_UNK D_006EF6E8;
extern M2C_UNK D_006EF6F0;
extern M2C_UNK D_006F0DC8;
extern M2C_UNK D_006F1728;
extern M2C_UNK D_006F1788;
extern M2C_UNK D_006F19D0;
extern M2C_UNK D_006F1A00;
extern s8 D_0072D4B0;



/*
Decompilation failure in function func_00522BD8:
Cannot find branch target .L00522BC4
*/

void func_0052B2D4(void **arg0) {
    func_0029B120();
    if (!isDemo()) {
        M2C_FIELD(*arg0, void (**)(void **), 0x14)(arg0);
    }
}
