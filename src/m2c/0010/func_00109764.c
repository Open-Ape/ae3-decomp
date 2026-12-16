#include "common.h"
#include "m2c_macros.h"

s32 func_00105C74();                   /* extern */
M2C_UNK func_00105E18();                         /* extern */
s32 func_0010BF1C();          /* extern */
s32 func_0010C028();          /* extern */
s32 func_0010C134();          /* extern */
s32 func_0010C240();          /* extern */
f32 func_0010C3DC(); /* extern */
M2C_UNK func_0010D530();                   /* extern */
M2C_UNK func_0010E024(); /* extern */
M2C_UNK func_0010E2FC();     /* extern */
M2C_UNK func_0010F89C();                     /* extern */
M2C_UNK func_0010F8AC();                     /* extern */
M2C_UNK func_0010F8BC();                         /* extern */
s32 func_001C55B4();                                /* extern */
void *func_001CEBC4();                   /* extern */
s32 func_001CEC08();                      /* extern */
s32 func_00207F78();                                /* extern */
M2C_UNK func_0020AE70(); /* extern */
M2C_UNK func_0020AF68();    /* extern */
void *func_0020B130();                        /* extern */
void *func_0020BA94();                              /* extern */
M2C_UNK func_0020BC18();                            /* extern */
M2C_UNK func_0020BC24();                            /* extern */
M2C_UNK func_0020BC3C();           /* extern */
M2C_UNK func_0020BD78();        /* extern */
void **func_00221644();                         /* extern */
M2C_UNK func_00234FEC();     /* extern */
s32 func_0023C168();                     /* extern */
s32 func_0023CDB4();                             /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK func_002478EC();                   /* extern */
M2C_UNK func_00247A9C(); /* extern */
M2C_UNK func_00247C1C(); /* extern */
M2C_UNK func_00247CAC(); /* extern */
M2C_UNK func_00247D3C(); /* extern */
M2C_UNK func_00247D84();  /* extern */
M2C_UNK func_002480B8(); /* extern */
s32 func_0025F0CC();                                /* extern */
s64 func_0025F14C();                        /* extern */
M2C_UNK func_0025F5DC();               /* extern */
M2C_UNK func_00285494(); /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
void func_002855C4(void *, s128, s128, void *, u8);  /* extern */
M2C_UNK func_0028565C(); /* extern */
M2C_UNK func_0028572C();     /* extern */
M2C_UNK func_00285774();    /* extern */
M2C_UNK func_002857AC();   /* extern */
s32 func_00288498();       /* extern */
void **func_0032161C();                             /* extern */
s32 func_003216BC();                                /* extern */
void **func_0032D214();                             /* extern */
void *func_00359E74();               /* extern */
M2C_UNK func_0035A8D0();         /* extern */
M2C_UNK func_0035AB88();           /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
s32 func_0036F508();         /* extern */
M2C_UNK func_0038BF50();                          /* extern */
M2C_UNK func_0038BF68();           /* extern */
s32 func_0038FCC4(); /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
void ***func_0041B800();                     /* extern */
s64 func_0041B8B0();                             /* extern */
M2C_UNK func_00428B80();                   /* extern */
M2C_UNK func_00441F40();          /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);          /* extern */
s128 func_0044BD80(); /* extern */
M2C_UNK func_0044BE94();                   /* extern */
s128 func_0044C3C8();              /* extern */
M2C_UNK func_0044D264();   /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK, s32, u16, u8); /* extern */
M2C_UNK strcat(void *, s32);                        /* extern */
void func_0010611C(); /* static */
s128 func_001063EC();                  /* static */
f32 func_00106E84();            /* static */
void func_00107948(); /* static */
s32 func_00108F0C();                      /* static */
void func_00109644(); /* static */
void func_00109680(); /* static */
void func_001096A0(); /* static */
void func_001096C4();                     /* static */
void func_001097E8();                     /* static */
extern M2C_UNK D_0010C488;
extern s32 D_00630240;
extern s32 D_00630244;
extern f32 D_00635488;
extern u8 D_006354E0;
extern u8 D_006354EA;
extern s128 D_00649110;
extern M2C_UNK D_00649910;
extern M2C_UNK D_00698E48;
extern s64 D_006A2F28;
extern void ***D_006A3320;
extern M2C_UNK D_006A33A8;
extern M2C_UNK D_006A3400;
extern s128 D_006B9850;
extern f32 D_006B98E8;
extern f32 D_006B98EC;
extern s128 D_006B98F0;
extern s128 D_006B9900;
extern f32 D_006B9918;
extern f32 D_006B991C;
extern f32 D_006B9920;
extern f32 D_006B9924;
extern f32 D_006B9928;
extern f32 D_006B992C;
extern f32 D_006B9930;
extern M2C_UNK D_006B9938;
extern M2C_UNK D_006B9940;
extern M2C_UNK D_006B9950;
extern M2C_UNK D_006B9970;
extern M2C_UNK D_006B9988;
extern M2C_UNK D_006B9990;
extern f32 D_006B999C;
extern f32 D_006B99A0;
extern f32 D_006B99A4;
extern s128 D_006B99B0;
extern f32 D_006B99C0;
extern f32 D_006B99C4;
extern f32 D_006B99C8;
extern s128 D_006B99D0;
extern M2C_UNK D_006B99E8;
extern f32 D_006B99FC;
extern M2C_UNK D_006B9A00;
extern M2C_UNK D_006B9A08;
extern M2C_UNK D_006B9A18;
extern M2C_UNK D_006B9A38;
extern f32 D_006B9A48;
extern f32 D_0070C5B8;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_0072DBE8;
extern s128 D_0072DBF0;
extern s8 D_0072DC30;
extern M2C_UNK D_0072DC40;

void func_00109764(s32 *arg0) {
    s32 i;
    s32 ok;

    ok = 0;
    if (D_006354EA != 0) {
        ok = D_006354E0 == 0;
    }
    if ((u8)ok) {
        for (i = 0; i < *arg0; i++) {
            func_001097E8((u8 *)arg0 + i * 0x90 + 0x10);
        }
    }
}
