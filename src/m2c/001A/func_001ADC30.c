#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK func_0016525C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0016563C(M2C_UNK *, s128 *, s128 *);   /* extern */
M2C_UNK func_0017CD94(void *);                      /* extern */
M2C_UNK func_0017D1F0(void *, void *, s32, s32);    /* extern */
M2C_UNK func_0017DA00(void *, M2C_UNK);             /* extern */
M2C_UNK func_0017DA10(void *, f32);                 /* extern */
M2C_UNK func_0017E988(void *, f32, f32, f32);       /* extern */
M2C_UNK func_00180A5C(s32, M2C_UNK);                /* extern */
M2C_UNK func_001865F8(s128 *);                      /* extern */
M2C_UNK func_0018904C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018953C(void *, M2C_UNK);             /* extern */
void *func_0018A09C(void *, M2C_UNK);               /* extern */
M2C_UNK func_0018AA4C(s32);                         /* extern */
M2C_UNK func_0018AC68(s32);                         /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
s128 func_0018C268(M2C_UNK *);                      /* extern */
M2C_UNK func_0018D45C(void *);                      /* extern */
s128 func_00190900(s128 *);                         /* extern */
s128 func_001A727C(void *, s128);                   /* extern */
void *func_001DA1D4(s32);                           /* extern */
void *func_001DB9A4(s32, M2C_UNK);                  /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
s32 func_0021B788(s32, s128, M2C_UNK);              /* extern */
s128 func_0021BF58(s32, s128, s128, s32 *, f32);    /* extern */
s128 func_00235940(s32, s128);                      /* extern */
M2C_UNK func_00239624(void *);                      /* extern */
M2C_UNK func_00275C90(s32);                         /* extern */
M2C_UNK func_00276234(void *, s128 *);              /* extern */
M2C_UNK func_0027651C(void *, s32);                 /* extern */
s32 func_00276530(void *);                          /* extern */
M2C_UNK func_00276F68(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
s32 func_00277D0C(void *, void *, s128 *);          /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
M2C_UNK func_0029023C(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0035AB88(void *, s32);                 /* extern */
M2C_UNK func_0036252C(M2C_UNK, M2C_UNK);            /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036DEC8(f32);                             /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
f32 func_0036F4D4(M2C_UNK *, s128, s128, s128, s128); /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
f32 func_00428C18(s32, M2C_UNK *);                  /* extern */
s32 func_00428C48(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_004363D8(void *, void *);              /* extern */
M2C_UNK func_0043DF08(s32);                         /* extern */
M2C_UNK func_0043FBF0(void *);                      /* extern */
M2C_UNK func_00441F40(s128 *, s32);                 /* extern */
M2C_UNK func_0044BD3C(f32, f32, f32, f32);          /* extern */
M2C_UNK func_0044BE94(s32 *);                       /* extern */
f32 func_0049E974(M2C_UNK);                         /* extern */
void *func_004A06CC();                              /* extern */
M2C_UNK func_004C594C(void *);                      /* extern */
s32 strcmp(s32, M2C_UNK *);                         /* extern */
extern f32 D_00635488;
extern M2C_UNK D_00698E48;
extern s64 D_006A2F28;
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A77F0;
extern M2C_UNK D_006AB480;
extern M2C_UNK D_006AB530;
extern M2C_UNK D_006ACD08;
extern f32 D_006D0128;
extern f32 D_006D14C0;
extern f32 D_006D14C4;
extern f32 D_006D14C8;
extern f32 D_006D14CC;
extern f32 D_006D14D0;
extern M2C_UNK D_006D17F0;
extern M2C_UNK D_006D1810;
extern M2C_UNK D_006D1830;
extern M2C_UNK D_006D1850;
extern M2C_UNK D_006D1870;
extern M2C_UNK D_006D1890;
extern M2C_UNK D_006D1898;
extern M2C_UNK D_006D18A0;
extern M2C_UNK D_006D18A8;
extern f32 D_006D18B0;
extern f32 D_006D18B4;
extern f32 D_006D3860;
extern f32 D_006D3864;
extern f32 D_006D3868;
extern f32 D_006D386C;
extern s128 D_006D5190;
extern s128 D_006D51A0;
extern s128 D_006D51B0;
extern f32 D_006D5278;
extern f32 D_006D527C;
extern s8 D_0072C890;
extern M2C_UNK *D_0072C920;
extern M2C_UNK D_00732B10;
extern M2C_UNK D_00733B50;
extern s8 D_00735080;
extern s8 D_00735148;
extern M2C_UNK D_00735180;
extern M2C_UNK *D_007351A0;

void func_001ADC30(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;

    if (M2C_FIELD(arg2, s32 *, 0x708) != 0) {
        var_a1 = (func_00276530(M2C_FIELD(arg2, void **, 0x48)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    func_0027651C(M2C_FIELD(arg2, void **, 0x48), var_a1);
}
