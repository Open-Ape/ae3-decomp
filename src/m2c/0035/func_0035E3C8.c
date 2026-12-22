#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001656F4();                     /* extern */
s32 func_001D8530();                    /* extern */
s32 func_001D8594();                                /* extern */
M2C_UNK func_001E1F5C();             /* extern */
M2C_UNK func_001EF33C();                      /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_002081F4();                /* extern */
void *func_0020B468();                           /* extern */
s32 func_0020B470();                             /* extern */
s32 func_00246F88();                  /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                     /* extern */
M2C_UNK func_0031AD24();                      /* extern */
M2C_UNK func_0031C390();                    /* extern */
M2C_UNK func_00347F6C();                  /* extern */
M2C_UNK func_0034C9A8();                /* extern */
s32 func_00350754();                                /* extern */
s32 func_00350970();                                /* extern */
s32 func_00350988();                                /* extern */
M2C_UNK func_00350C18(); /* extern */
M2C_UNK func_00350D5C();            /* extern */
M2C_UNK func_00352944();                         /* extern */
M2C_UNK func_00352B48();                            /* extern */
M2C_UNK func_00352CA4();                            /* extern */
M2C_UNK func_0035377C();                         /* extern */
M2C_UNK func_00358F18();              /* extern */
M2C_UNK func_00359368();                         /* extern */
M2C_UNK func_0035AB88();                      /* extern */
M2C_UNK func_0035C378();                    /* extern */
M2C_UNK func_0035C44C();                    /* extern */
M2C_UNK func_0035CFCC();                            /* extern */
M2C_UNK func_0035D4A4();                         /* extern */
s32 func_0035DABC();                      /* extern */
M2C_UNK func_0035DC24();                         /* extern */
s32 func_0035DF30();                           /* extern */
s32 func_0035E0B8();                           /* extern */
s32 func_0035E1F4();                      /* extern */
M2C_UNK func_00361918();                   /* extern */
M2C_UNK func_00361AD4();                        /* extern */
s32 func_00362178();                          /* extern */
M2C_UNK func_0036D6F4();                 /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
s32 func_0036F508();         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                                /* extern */
M2C_UNK func_00370560();              /* extern */
M2C_UNK func_003F7708();                 /* extern */
M2C_UNK func_003F7780();                /* extern */
M2C_UNK func_003F7D58();                      /* extern */
M2C_UNK func_00401120();                    /* extern */
M2C_UNK func_004012E0();                         /* extern */
M2C_UNK func_004014F8();  /* extern */
M2C_UNK func_0041A3B0();                       /* extern */
M2C_UNK func_0041A3D8();                         /* extern */
s8 *func_0041B800();                         /* extern */
M2C_UNK func_0042B528();     /* extern */
s32 func_0042CE60();                          /* extern */
M2C_UNK func_00432630(); /* extern */
M2C_UNK func_00435D60(); /* extern */
s32 func_00435E80();                             /* extern */
s32 func_00435EA0();                 /* extern */
s32 func_00436DC0();   /* extern */
s32 func_00439580();           /* extern */
M2C_UNK func_00441F40();              /* extern */
M2C_UNK func_005B1B00();              /* extern */
s32 func_005B47D0();          /* extern */
M2C_UNK func_005B4838();           /* extern */
M2C_UNK func_005B558C();                /* extern */
M2C_UNK func_005B559C();                       /* extern */
M2C_UNK func_005B55E0();           /* extern */
M2C_UNK func_005B55F0();             /* extern */
M2C_UNK func_005B5600();                   /* extern */
M2C_UNK func_005B5608();                         /* extern */
M2C_UNK func_005B62E0();                       /* extern */
M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */
M2C_UNK func_00627600();            /* extern */
void *func_0035127C();        /* static */
s32 func_003512F4();          /* static */
void func_00351324();         /* static */
void func_00351358();                     /* static */
s32 func_00352868();                      /* static */
s32 *func_0035E744();                       /* static */
extern M2C_UNK D_003578CC;
extern M2C_UNK D_00649910;
extern s32 D_006975A0;
extern s32 D_00697640;
extern M2C_UNK D_00697658;
extern M2C_UNK D_00697C40;
extern s32 D_00697CF0;
extern s32 D_00697CF8;
extern M2C_UNK D_00697D00;
extern M2C_UNK D_00697D08;
extern void *D_00697D28;
extern s8 *D_00697F10;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006B3A18;
extern M2C_UNK D_006B3C10;
extern s8 *D_006B3EB0;
extern M2C_UNK D_006B3EC0;
extern M2C_UNK D_00713128;
extern M2C_UNK D_007131B0;
extern M2C_UNK D_007140C0;
extern M2C_UNK D_00714218;
extern u8 D_0072BFB4;
extern M2C_UNK D_00742308;
extern M2C_UNK D_00742C48;
extern s32 D_00742CB4;
extern void *D_00744CD0;

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad[0x24];
#else
    u8 pad[0x64];
#endif
    s32 *p[2];
} S742C48;

s32 func_0035E3C8(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (*((S742C48 *)&D_00742C48)->p[i] != 0) {
            count++;
        }
    }
    return count;
}
