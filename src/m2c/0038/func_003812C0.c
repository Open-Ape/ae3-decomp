#include "common.h"
#include "m2c_macros.h"

M2C_UNK StartThread(s32, M2C_UNK);                  /* extern */
f32 cosf(f32);                                      /* extern */
s32 deflate(void *, M2C_UNK);                       /* extern */
s32 deflateEnd(void *);                             /* extern */
s32 deflateInit_(void *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
s32 func_001651E4(void *);                          /* extern */
M2C_UNK func_0016525C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0020B498(void *, void *, s128, s128);  /* extern */
M2C_UNK func_0020B8F0(void *);                      /* extern */
M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DC84(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_002559A0();                                /* extern */
M2C_UNK func_0026D030(M2C_UNK *);                   /* extern */
M2C_UNK func_0026D0D0(M2C_UNK *);                   /* extern */
s32 func_0026D120(M2C_UNK *);                       /* extern */
s32 *func_0026D214(M2C_UNK *, s32);                 /* extern */
M2C_UNK func_0026DD4C(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026DDC8(M2C_UNK *);                   /* extern */
M2C_UNK func_0026DF38(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
void *func_0027240C(s32, s32);                      /* extern */
M2C_UNK func_00275460(void *, void *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00275DD8(void *, void *, s128, s128);  /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_00285EEC(M2C_UNK, s32, f32, f32);      /* extern */
M2C_UNK func_00285FD4(M2C_UNK, M2C_UNK, s32, M2C_UNK, f32, f32, f32); /* extern */
s32 func_0028A31C(s128, s128);                      /* extern */
s32 func_0028A53C(s32, void *);                     /* extern */
M2C_UNK func_002B167C(s32, s32, s32, s32, s32);     /* extern */
M2C_UNK func_00359E74(M2C_UNK *, s128);             /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00378B88(M2C_UNK *);                   /* extern */
M2C_UNK func_0039D108(void *, M2C_UNK);             /* extern */
M2C_UNK func_0039FF78(s32);                         /* extern */
M2C_UNK func_003A0038(s32, M2C_UNK, f32, f32, f32); /* extern */
s32 func_003A59C0(void *);                          /* extern */
M2C_UNK func_003A5AD0(M2C_UNK, void *, s128, s128); /* extern */
void *func_003A5EA8(void *);                        /* extern */
f32 func_003A5F8C(f32);                             /* extern */
M2C_UNK func_003A6070(void *);                      /* extern */
M2C_UNK func_003A69E4(void *, s128);                /* extern */
M2C_UNK func_003AC158(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK func_003AC1D0(M2C_UNK *, void *);           /* extern */
M2C_UNK func_003AC258(void *, void *);              /* extern */
M2C_UNK func_003AC690(M2C_UNK *, M2C_UNK *, M2C_UNK *, f32); /* extern */
s32 func_003AFB68(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003AFC08(s32 *);                       /* extern */
void *func_003AFE00(s32, s32);                        /* extern */
s32 func_003AFE58(s32, M2C_UNK, s32);               /* extern */
s32 func_003B0AA8(s32, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
s32 func_003B2AE0(s32, s32, s32, M2C_UNK);          /* extern */
void *func_003B3CE0(s32, M2C_UNK);                  /* extern */
s32 func_003B40F8(s32, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, s32 *);                      /* extern */
M2C_UNK func_003B7CB0(void *, s32);                 /* extern */
M2C_UNK func_003B94A8(s32, s32, s32);               /* extern */
M2C_UNK func_003BD2E0(void *, void *);              /* extern */
M2C_UNK func_003BD338(s128 *, s128 *, f32);         /* extern */
M2C_UNK func_003BD3B0(s128 *, M2C_UNK *, s128 *);   /* extern */
f32 func_003BD470(s128 *, s128 *);                  /* extern */
M2C_UNK func_003BDCC0(void *, void *, f32);         /* extern */
M2C_UNK func_003BDD38(void *, M2C_UNK *, M2C_UNK *); /* extern */
f32 func_003C1470(void *, s32, s32, void *);        /* extern */
s32 func_003C3A18(void *, s32, s128, void *);       /* extern */
s32 func_003FE108(void *, s32, s32);                /* extern */
M2C_UNK func_003FEC18(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_003FFA08(s32, s32);                    /* extern */
s32 func_00400890(s32);                             /* extern */
void *func_00403410(s32);                           /* extern */
M2C_UNK func_004037C0(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
s32 func_004358E0(M2C_UNK *, M2C_UNK *, s32);       /* extern */
M2C_UNK func_00435970(s32, s32, s32);               /* extern */
M2C_UNK func_00441F40(M2C_UNK *);                   /* extern */
s32 func_005256DC(M2C_UNK);                         /* extern */
M2C_UNK func_00619890(void *);                      /* extern */
s32 luaA_index();                                   /* extern */
void *luaA_indexAcceptable();                       /* extern */
M2C_UNK luaC_collectgarbage();                      /* extern */
s32 luaS_newlstr(void *, M2C_UNK, M2C_UNK);         /* extern */
M2C_UNK luaV_concat(void *, s32, s32);              /* extern */
f32 sinf(f32);                                      /* extern */
s32 strcmp(s32, M2C_UNK *);                         /* extern */
extern void *D_00649434;
extern s32 D_00649D60;
extern s32 D_0069A514;
extern M2C_UNK D_006B7328;
extern M2C_UNK D_006B7380;
extern M2C_UNK D_006B7398;
extern M2C_UNK D_006B73C0;
extern M2C_UNK D_0071CE90;
extern M2C_UNK D_0071CEA0;
extern M2C_UNK D_0071ECB8;
extern M2C_UNK D_0071ECC0;
extern M2C_UNK D_0071ECD0;
extern M2C_UNK D_0071ECD8;
extern M2C_UNK D_0071ECF0;
extern M2C_UNK D_0071ED08;
extern M2C_UNK D_0071ED18;
extern M2C_UNK D_0071ED28;
extern M2C_UNK D_0071ED38;
extern M2C_UNK D_0071ED48;
extern M2C_UNK D_0071ED58;
extern f32 D_0071ED70;
extern f32 D_0071ED74;
extern M2C_UNK D_0071EDA0;
extern M2C_UNK D_0071EDD0;
extern M2C_UNK D_0071EDF0;
extern M2C_UNK D_0071EE10;
extern M2C_UNK D_0071EE30;
extern M2C_UNK D_0071EE50;
extern M2C_UNK D_0071EE70;
extern M2C_UNK D_0071EE90;
extern M2C_UNK D_0071EEB0;
extern M2C_UNK D_0071EED0;
extern M2C_UNK D_0071EEF0;
extern M2C_UNK D_0071EF10;
extern M2C_UNK D_0071EF30;
extern M2C_UNK D_0071EF50;
extern M2C_UNK D_0071EF70;
extern M2C_UNK D_0071EF90;
extern M2C_UNK D_0071EFB0;
extern M2C_UNK D_0071EFD0;
extern M2C_UNK D_0071EFF0;
extern s128 D_0071F010;
extern M2C_UNK D_0071F030;
extern M2C_UNK D_0071F050;
extern M2C_UNK D_0071F070;
extern M2C_UNK D_0071F090;
extern M2C_UNK D_0071F0B0;
extern M2C_UNK D_0071F0D0;
extern M2C_UNK D_0071F0F0;
extern f32 D_0071F118;
extern f32 D_0071F11C;
extern f32 D_0071F120;
extern f32 D_0071F124;
extern f32 D_0071F128;
extern f32 D_0071F12C;
extern f32 D_007202AC;
extern f32 D_007202C0;
extern f32 D_00720B60;
extern f32 D_00720B64;
extern f32 D_00721768;
extern f32 D_00721770;
extern f32 D_00721774;
extern M2C_UNK D_00721878;
extern M2C_UNK D_0072C090;
extern u8 *D_0072C618;
extern s32 D_0072C61C;
extern M2C_UNK D_00745F98;
extern M2C_UNK func_003C5270;

void func_003812C0(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s1;

    temp_s1 = *arg0;
    if (temp_s1 != NULL) {
        temp_s0 = *temp_s1;
        if (temp_s0 != NULL) {
            func_00378B88(temp_s0);
            func_0041A3B0(temp_s0);
        }
        func_0041A3B0(temp_s1);
    }
}
