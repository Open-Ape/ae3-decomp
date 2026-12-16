#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK Sg2SepSetForceDsp();                        /* extern */
u64 __floatdidf(s64);                               /* extern */
s32 __muldi3(s32, s32);                             /* extern */
M2C_UNK _clearOnce(void *);                         /* extern */
s64 dpdiv(s64, u64);                                /* extern */
M2C_UNK func_003F6250(M2C_UNK, M2C_UNK *);          /* extern */
s32 func_003F63C0();                                /* extern */
M2C_UNK func_003F6540(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F65A8(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6698(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6700(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6768(M2C_UNK);                     /* extern */
s32 func_003F7E90(M2C_UNK);                         /* extern */
M2C_UNK func_003F7F58(s32);                         /* extern */
M2C_UNK func_003F80A0(s32);                         /* extern */
M2C_UNK func_003F8F60(s32 *);                       /* extern */
M2C_UNK func_003F9158(s32, M2C_UNK, s8, M2C_UNK);   /* extern */
M2C_UNK func_003FACB8(s32);                         /* extern */
M2C_UNK func_003FB1F0(s32);                         /* extern */
M2C_UNK func_003FB818();                            /* extern */
M2C_UNK func_003FBC70();                            /* extern */
M2C_UNK func_003FBCE8(s32, s32, s32, s32);          /* extern */
s32 func_003FBF00(s32);                             /* extern */
M2C_UNK func_003FC6F8(s32);                         /* extern */
M2C_UNK func_003FDAD8(s32, s32);                    /* extern */
s32 func_003FE108(void *, s32, s32);                /* extern */
M2C_UNK func_003FE6D0(s32, s64);                    /* extern */
M2C_UNK func_003FE8C8(s32, s32);                    /* extern */
M2C_UNK func_003FEC18(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_003FEDF8(s32, u8);                     /* extern */
M2C_UNK func_003FEFA0(s32, u8);                     /* extern */
M2C_UNK func_003FF530(s32, s32, u8);                /* extern */
M2C_UNK func_003FFA08(s32, s32);                    /* extern */
M2C_UNK func_003FFAE8(s32, s32);                    /* extern */
M2C_UNK func_003FFBD0(s32, s32);                    /* extern */
s32 func_004007B8();                                /* extern */
s32 func_004007C8(s32);                             /* extern */
M2C_UNK func_004007D8();                            /* extern */
s32 func_00400890(s32);                             /* extern */
s32 func_00400900(s32);                             /* extern */
s32 func_00400978(s32);                             /* extern */
s32 func_00400D90(void *);                          /* extern */
s32 func_00400E50(void *);                          /* extern */
M2C_UNK func_004014F8(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_00402AB0(s32);                             /* extern */
M2C_UNK func_00402AE8(s32, s32 *, s32 *);           /* extern */
s32 func_00402D90(s32);                             /* extern */
s32 func_00402DA0(s32, s32 *);                      /* extern */
M2C_UNK func_004030B0(M2C_UNK *);                   /* extern */
M2C_UNK func_00403118(M2C_UNK *);                   /* extern */
s32 func_00403408();                                /* extern */
M2C_UNK func_004037C0(s32);                         /* extern */
M2C_UNK func_00403BF0(s32 *, M2C_UNK);              /* extern */
M2C_UNK func_00407E90(M2C_UNK *);                   /* extern */
u64 func_00422D30(u64, u64);                    /* extern */
s32 func_00423B08(f32);                             /* extern */
u64 func_00423DC8(u64, u64);                        /* extern */
u64 func_00423E88(u64, s64);                        /* extern */
M2C_UNK func_00435B00(s32);                         /* extern */
M2C_UNK func_00435B20(s32);                         /* extern */
M2C_UNK func_004363D8(M2C_UNK *, void *);           /* extern */
M2C_UNK func_0043FBF0(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
u64 litodp(s32);                                    /* extern */
M2C_UNK memset(s32 *, M2C_UNK, M2C_UNK);            /* extern */
s32 sceSifCallRpc(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, s32); /* extern */
s32 sh_alloc(M2C_UNK, M2C_UNK *);                   /* extern */
s32 sh_iterator();                                  /* extern */
s32 sh_next_class();                                /* extern */
M2C_UNK sprintf(s8 *, M2C_UNK *, s32);              /* extern */
M2C_UNK strcat(s8 *, s8 *);                         /* extern */
M2C_UNK strcpy(u8 *);                               /* extern */
void func_003FAB98(s32 arg0);                       /* static */
void func_003FF3D0(s32 arg0, s32 arg1);             /* static */
s32 func_00400848(s32 arg0);                        /* static */
s32 *func_00400920(s32);                            /* static */
s32 func_00402028();                                /* static */
s32 func_00402CF8(s32 arg0, u8 arg1);               /* static */
s32 func_00402DC8(s32 arg0, s32 *arg1, s32 *arg2);  /* static */
s32 *func_00403410(s32 arg0);                       /* static */
s32 func_00403808(s32 arg0);                        /* static */
extern M2C_UNK D_003FCE80;
extern M2C_UNK D_0069DD60;
extern M2C_UNK D_0069DE68;
extern M2C_UNK D_0069E1E0;
extern s32 D_0069E330;
extern M2C_UNK D_00727AA0;
extern u8 D_00728030;
extern M2C_UNK D_007280F8;
extern M2C_UNK D_00728138;
extern M2C_UNK D_00728178;
extern M2C_UNK D_00728198;
extern M2C_UNK D_007281E0;
extern M2C_UNK D_007282C0;
extern s32 D_0072C4B8;
extern M2C_UNK D_0072C4C0;
extern f32 D_0072C4F0;
extern M2C_UNK D_0072C518;
extern s8 D_0072C550;
extern s32 D_0072C554;
extern s64 D_0072C558;
extern s64 D_0072C560;
extern s64 D_0072C598;
extern s32 D_0072C5A8;
extern s32 D_0072C5C4;
extern s32 D_0072C614;
extern u8 *D_0072C618;
extern s32 D_0072C61C;
extern s32 D_0072C620;
extern s32 D_0072C624;
extern s32 D_0072C628;
extern s32 D_0072C62C;
extern s32 D_0072C630;
extern s32 D_0072C634;
extern s32 D_0072C638;
extern s32 D_0072C63C;
extern s32 D_0072C648;
extern s32 D_0072C64C;
extern s32 D_0072C650;
extern s32 D_0072C654;
extern s32 D_0072C658;
extern s32 D_0072C65C;
extern s32 D_0072C660;
extern s32 D_0072C664;
extern s32 D_0072C668;
extern s32 D_0072C66C;
extern s32 D_0072C670;
extern s32 D_0072C674;
extern s32 D_0072C678;
extern s32 D_0072C67C;
extern s32 D_0072C680;
extern s32 D_0072C684;
extern u8 D_0072C688;
extern s32 D_0072C68C;
extern M2C_UNK (*D_0072C690)(u8, s32, u8);
extern s32 D_0072C694;
extern s32 D_0072C698;
extern s32 D_0072C69C;
extern s32 D_0072C6A0;
extern void *D_00746FB0;
extern M2C_UNK D_00747080;
extern M2C_UNK D_0074B080;
extern M2C_UNK D_0074B240;
extern M2C_UNK D_0074B280;
extern M2C_UNK D_0074B500;
extern M2C_UNK D_0074B700;
extern M2C_UNK D_0074E280;
extern s32 D_0074E350;
extern s32 D_0074E440;
extern M2C_UNK D_0074E840;
extern M2C_UNK D_0074F840;
extern M2C_UNK D_0074FDC0;
extern M2C_UNK D_00755940;
extern M2C_UNK D_00755A40;
extern M2C_UNK D_00757D40;
extern M2C_UNK D_00757DC0;
extern s32 D_00757E00;
extern M2C_UNK func_003F8B98;
extern M2C_UNK func_003FFC70;
extern M2C_UNK func_00401950;

s32 func_004027E8(u64 arg0) {
    if (arg0 != 0) {
        func_003FBCE8(0x1C, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), 0);
    }
    return 0;
}
