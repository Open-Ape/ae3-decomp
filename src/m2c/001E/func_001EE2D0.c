#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 q[2]; } M2CBlk2;

s32 DIntr();                                        /* extern */
M2C_UNK _ZN10FileSystem9cacheFileEv(void *);        /* extern */
M2C_UNK free(M2C_UNK **);                           /* extern */
M2C_UNK **func_00101674();              /* extern */
M2C_UNK func_0015C040(); /* extern */
M2C_UNK func_0015C0B4();             /* extern */
M2C_UNK func_0015C0F0();                        /* extern */
u8 *func_0015C1E8();                                /* extern */
s32 func_0015DB58();                             /* extern */
M2C_UNK func_0015DB9C();                   /* extern */
M2C_UNK func_0015DC24();                   /* extern */
M2C_UNK func_0015DC68(); /* extern */
void *func_001CA5A8();                   /* extern */
s32 func_001CA5EC();                      /* extern */
void *func_001CAC1C();                   /* extern */
s32 func_001CAC60();                                /* extern */
s32 func_001D9DE8();                             /* extern */
M2C_UNK func_001D9EBC();                 /* extern */
void **func_001DA1D4();                       /* extern */
s32 func_001DA880(); /* extern */
M2C_UNK func_001DA940(); /* extern */
s32 func_001DAC20(); /* extern */
s32 func_001DAF20(); /* extern */
M2C_UNK func_001DB164();       /* extern */
M2C_UNK func_001DB428(); /* extern */
M2C_UNK func_001DB6A4();       /* extern */
M2C_UNK func_001DB798();              /* extern */
void *func_001DB9A4();                   /* extern */
void **func_001DD6B0();                             /* extern */
s32 func_001DD6F8();                             /* extern */
M2C_UNK func_001DE4FC();                         /* extern */
void *func_001DE9D4();                              /* extern */
s32 func_001DEA4C();                          /* extern */
M2C_UNK func_001DEA58();            /* extern */
M2C_UNK func_001DEAE8();          /* extern */
M2C_UNK func_001DF3A0();            /* extern */
M2C_UNK func_001DF98C();           /* extern */
s32 func_001DFA98();                            /* extern */
s32 func_001DFC2C();                                /* extern */
u32 func_001DFE0C();                             /* extern */
s32 func_001E11E8();            /* extern */
u32 func_001E1A58();                         /* extern */
s32 func_001E1FA4();                  /* extern */
M2C_UNK func_001E2658();            /* extern */
M2C_UNK func_001E26A4();                 /* extern */
M2C_UNK func_001E26AC();            /* extern */
M2C_UNK func_001E26B8();            /* extern */
M2C_UNK func_001E26CC();                 /* extern */
M2C_UNK func_001E2BC8();                      /* extern */
M2C_UNK func_001E2CDC();                 /* extern */
M2C_UNK func_001E2F5C();     /* extern */
s32 func_001E39C4();                          /* extern */
M2C_UNK func_001E39CC();                      /* extern */
M2C_UNK func_001E3A4C();                   /* extern */
M2C_UNK func_001E3F04();      /* extern */
s32 func_001E4934();                          /* extern */
M2C_UNK func_001E4CF4();                 /* extern */
M2C_UNK func_001E4D54();                 /* extern */
M2C_UNK func_001E5CF0();                 /* extern */
M2C_UNK func_001E5F48();             /* extern */
u16 func_001E5F60();                             /* extern */
M2C_UNK func_001E6838();                         /* extern */
s32 func_001E68B4();                          /* extern */
M2C_UNK func_001E703C();                      /* extern */
u32 func_001E7C40();               /* extern */
M2C_UNK func_001E7D10();                  /* extern */
f32 func_001E85C0();                                /* extern */
void *func_001E96BC();                           /* extern */
s32 func_001E96DC();                       /* extern */
f32 func_001EB958();                          /* extern */
void *func_001ECD78();                           /* extern */
s32 func_001ECE88();                          /* extern */
u16 func_001ED458();                             /* extern */
void *func_001ED83C();                      /* extern */
M2C_UNK func_001EE694();                            /* extern */
M2C_UNK func_001EEAF0();                      /* extern */
s32 func_001EEE34();                                /* extern */
M2C_UNK func_001EF084();             /* extern */
M2C_UNK func_001EF33C();                  /* extern */
M2C_UNK func_001EF424();                      /* extern */
s32 func_001EF4CC();              /* extern */
M2C_UNK func_001EF664();                   /* extern */
M2C_UNK func_001EF708();           /* extern */
s32 func_001EF82C();               /* extern */
s32 func_001EFA94();              /* extern */
s32 func_001EFC10();                                /* extern */
M2C_UNK func_001F0268();                      /* extern */
M2C_UNK func_001F04BC();             /* extern */
s32 func_001F1210();                             /* extern */
s32 func_001F1258();                             /* extern */
M2C_UNK func_001F12B0();     /* extern */
M2C_UNK func_001F28C4(); /* extern */
s32 func_00246F88();                  /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4B0();                        /* extern */
f32 func_002BB1D0();             /* extern */
s32 func_002BB2B0();         /* extern */
M2C_UNK func_002BB3BC(); /* extern */
M2C_UNK func_003583F0();      /* extern */
M2C_UNK func_00359024();                  /* extern */
s128 func_0035A17C();                 /* extern */
M2C_UNK func_0035AB88();           /* extern */
void *func_003704E8();                /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_00370560();              /* extern */
s32 func_003705AC();                                /* extern */
s64 func_003B11D0(); /* extern */
M2C_UNK func_00415988();                   /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_00415AD8();                   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0041A3D8();                         /* extern */
M2C_UNK **func_0041B800();                   /* extern */
u32 func_0041B8B0();                                /* extern */
M2C_UNK func_0042BDA0(); /* extern */
M2C_UNK func_00435D60();                     /* extern */
s32 func_00435E80();                             /* extern */
M2C_UNK func_004363D8();              /* extern */
s32 func_00438E28();    /* extern */
M2C_UNK func_0043C100();                   /* extern */
M2C_UNK func_0043FBF0();              /* extern */
void *func_0044E280();                       /* extern */
M2C_UNK *func_0044E420();                    /* extern */
M2C_UNK func_004630C8();         /* extern */
M2C_UNK func_0049A688();                   /* extern */
M2C_UNK func_0049BF08(); /* extern */
M2C_UNK func_0049C0A4(); /* extern */
M2C_UNK func_0049C148();                  /* extern */
M2C_UNK func_0049C150();                       /* extern */
M2C_UNK func_004C594C();                      /* extern */
M2C_UNK func_004C598C();          /* extern */
M2C_UNK func_004C59CC();    /* extern */
M2C_UNK func_004C5A28();      /* extern */
M2C_UNK func_004C5AFC();             /* extern */
s32 func_004C5DF4();     /* extern */
M2C_UNK func_004C5EC0();       /* extern */
M2C_UNK func_004C6334(); /* extern */
s32 func_004C6F18();                      /* extern */
M2C_UNK func_004C8C08();                 /* extern */
M2C_UNK func_004C8DCC();      /* extern */
M2C_UNK func_004C8E10(); /* extern */
M2C_UNK func_004C8F68();      /* extern */
M2C_UNK func_004C8FD4();              /* extern */
M2C_UNK func_004C981C();                       /* extern */
M2C_UNK func_004C986C();          /* extern */
M2C_UNK func_004C9B58();       /* extern */
M2C_UNK func_004C9CB4(); /* extern */
M2C_UNK func_004C9E10();        /* extern */
M2C_UNK func_004C9E54(); /* extern */
M2C_UNK func_004C9FAC();        /* extern */
M2C_UNK func_004CA020();        /* extern */
M2C_UNK func_004CA3A8();      /* extern */
M2C_UNK func_004CA8B0();       /* extern */
M2C_UNK func_004CAF28(); /* extern */
M2C_UNK func_004CB1A0();                  /* extern */
M2C_UNK func_004CB644();                      /* extern */
M2C_UNK func_004CB8B8();  /* extern */
M2C_UNK func_004CBD2C();              /* extern */
M2C_UNK func_004CBD84();         /* extern */
f32 *func_004CBDFC();                  /* extern */
M2C_UNK func_004CBEAC();          /* extern */
s32 func_004CBF4C();          /* extern */
M2C_UNK func_004CBF7C();           /* extern */
M2C_UNK func_004CBFB0();               /* extern */
void **func_004CC0C8();           /* extern */
M2C_UNK func_004CE618();   /* extern */
M2C_UNK func_004CE68C();      /* extern */
M2C_UNK func_004CE6D0(); /* extern */
M2C_UNK func_004CEBCC();                  /* extern */
s32 *func_004CEBD4();                  /* extern */
M2C_UNK func_004CEC84();              /* extern */
M2C_UNK func_00626C68();                  /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00626D48();           /* extern */
M2C_UNK func_00626D78(); /* extern */
M2C_UNK func_00626F38(); /* extern */
M2C_UNK func_00626F40();                  /* extern */
M2C_UNK func_00626FB0();      /* extern */
M2C_UNK func_00627128(); /* extern */
M2C_UNK func_006271F8();                  /* extern */
M2C_UNK func_00627248();  /* extern */
M2C_UNK func_00627550();      /* extern */
M2C_UNK func_00627600();  /* extern */
M2C_UNK func_00627718();      /* extern */
M2C_UNK func_00627A78(); /* extern */
M2C_UNK *func_00627C48();                 /* extern */
s32 func_00627E60();          /* extern */
M2C_UNK func_00627FC0();           /* extern */
void *malloc(M2C_UNK);                              /* extern */
s32 memcmp(M2C_UNK *, M2C_UNK *, u32);              /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, u32);                /* extern */
M2C_UNK memmove(M2C_UNK *, u32, u32);               /* extern */
M2C_UNK sceClose(s32);                              /* extern */
M2C_UNK sceDclose(s32);                             /* extern */
s32 sceDopen(s32);                                  /* extern */
s32 sceDread(s32, void *);                          /* extern */
M2C_UNK sceLseek(s32, s32, M2C_UNK);                /* extern */
s32 sceOpen(M2C_UNK *, M2C_UNK);                    /* extern */
s32 sceRead(s32, M2C_UNK **, s32);                  /* extern */
s32 sceWrite(s32, s32, M2C_UNK);                    /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
M2C_UNK strcpy(void *, u32);                        /* extern */
u32 strlen(u32, s128, s128);                        /* extern */
s32 strncmp(M2C_UNK *, M2C_UNK *, M2C_UNK);         /* extern */
M2C_UNK strncpy(s8 *, M2C_UNK *, s32);              /* extern */
void func_001E3CE4();      /* static */
void func_001E5FCC(); /* static */
void *func_001E7B80(); /* static */
void *func_001E7C60(); /* static */
void *func_001EC440();                      /* static */
void *func_001ED4A0();                      /* static */
s32 func_001EE6E4();                      /* static */
void func_001F0430();  /* static */
extern s32 D_0063526C;
extern s32 D_00635480;
extern s32 D_006354CC;
extern M2C_UNK D_0063F800;
extern void *D_0063F8E0;
extern M2C_UNK **D_0063F8E4;
extern M2C_UNK D_0063F8E8;
extern s32 D_0063F904;
extern s32 D_0063F908;
extern s32 D_0063F918;
extern s32 D_0063F91C;
extern M2C_UNK D_0063F940;
extern void **D_0063F968;
extern void *D_0063F96C;
extern s32 *D_0063F974;
extern M2C_UNK D_0063F980;
extern s32 D_0063F984;
extern s32 D_0063F9BC;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5B18;
extern M2C_UNK D_006A5B48;
extern M2C_UNK D_006AD5A8;
extern M2C_UNK D_006AD5E0;
extern M2C_UNK D_006AD618;
extern M2C_UNK D_006AD6A8;
extern M2C_UNK D_006AD828;
extern M2C_UNK D_006D7518;
extern M2C_UNK D_006D7520;
extern M2C_UNK D_006D7528;
extern M2C_UNK D_006D7540;
extern M2C_UNK D_006D7550;
extern M2C_UNK D_006D7568;
extern M2C_UNK D_006D7580;
extern M2C_UNK D_006D7590;
extern M2C_UNK D_006D75A0;
extern M2C_UNK D_006D75B0;
extern M2C_UNK D_006D75C0;
extern M2C_UNK D_006D75D0;
extern M2C_UNK D_006D75E0;
extern M2C_UNK D_006D75E8;
extern M2C_UNK D_006D75F8;
extern M2C_UNK D_006D7610;
extern M2C_UNK D_006D7620;
extern M2C_UNK D_006D7630;
extern M2C_UNK D_006D7640;
extern f32 D_006D7650;
extern f32 D_006D7654;
extern f32 D_006D7658;
extern f32 D_006D765C;
extern f32 D_006D7660;
extern f32 D_006D7664;
extern f32 D_006D7668;
extern f32 D_006D766C;
extern f32 D_006D7670;
extern f32 D_006D7674;
extern M2C_UNK D_006D76A0;
extern M2C_UNK D_006D76A8;
extern M2C_UNK D_006D76B0;
extern M2C_UNK D_006D76C8;
extern M2C_UNK D_006D76E0;
extern M2C_UNK D_006D76F0;
extern M2C_UNK D_006D7708;
extern M2C_UNK D_006D7720;
extern M2C_UNK D_006D7730;
extern M2C_UNK D_006D7740;
extern M2C_UNK D_006D7750;
extern M2C_UNK D_006D7758;
extern M2C_UNK D_006D7770;
extern M2C_UNK D_006D7788;
extern M2C_UNK D_006D77A8;
extern M2C_UNK D_006D77B8;
extern M2C_UNK D_006D77C8;
extern M2C_UNK D_006D77E0;
extern M2C_UNK D_006D77F0;
extern M2C_UNK D_006D7800;
extern M2C_UNK D_006D7810;
extern M2C_UNK D_006D7820;
extern M2C_UNK D_006D7830;
extern M2C_UNK D_006D7840;
extern M2C_UNK D_006D7850;
extern M2C_UNK D_006D7868;
extern M2C_UNK D_006D7878;
extern M2C_UNK D_006D7888;
extern M2C_UNK D_006D7898;
extern M2C_UNK D_006D78A8;
extern M2C_UNK D_006D78B8;
extern M2C_UNK D_006D78C8;
extern M2C_UNK D_006D78E0;
extern M2C_UNK D_006D78F0;
extern M2C_UNK D_006D7930;
extern M2C_UNK D_006D7938;
extern M2C_UNK D_006D7940;
extern M2C_UNK D_006D7950;
extern M2C_UNK D_006D7960;
extern M2C_UNK D_006D7970;
extern M2C_UNK D_006D7978;
extern M2C_UNK D_006D7990;
extern M2C_UNK D_006D79A8;
extern M2C_UNK D_006D79C0;
extern M2C_UNK D_006D79D8;
extern f32 D_006D79EC;
extern f32 D_006D79F0;
extern f32 D_006D79F4;
extern f32 D_006D79F8;
extern f32 D_006D79FC;
extern f32 D_006D7A00;
extern f32 D_006D7A04;
extern M2C_UNK D_006D7A30;
extern M2C_UNK D_006D7A38;
extern M2C_UNK D_006D7A40;
extern M2C_UNK D_006D7A58;
extern M2C_UNK D_006D7A68;
extern M2C_UNK D_006D7A78;
extern M2C_UNK D_006D7A90;
extern M2C_UNK D_006D7AA0;
extern M2C_UNK D_006D7AB0;
extern M2C_UNK D_006D7AC0;
extern M2C_UNK D_006D7AD0;
extern M2C_UNK D_006D7AE0;
extern M2C_UNK D_006D7AF0;
extern M2C_UNK D_006D7B00;
extern M2C_UNK D_006D7B10;
extern M2C_UNK D_006D7B20;
extern M2C_UNK D_006D7B30;
extern M2C_UNK D_006D7B40;
extern M2C_UNK D_006D7B50;
extern M2C_UNK D_006D7B60;
extern M2C_UNK D_006D7B68;
extern M2C_UNK D_006D7B70;
extern M2C_UNK D_006D7B78;
extern M2C_UNK D_006D7B88;
extern M2C_UNK D_006D7B98;
extern M2C_UNK D_006D7BA8;
extern M2C_UNK D_006D7BB8;
extern M2C_UNK D_006D7BC8;
extern M2C_UNK D_006D7BE0;
extern M2C_UNK D_006D7BF0;
extern M2C_UNK D_006D7C00;
extern M2C_UNK D_006D7C10;
extern f32 D_006D7C1C;
extern f32 D_006D7C20;
extern f32 D_006D7C24;
extern f32 D_006D7C28;
extern f32 D_006D7C2C;
extern f32 D_006D7C30;
extern f32 D_006D7C34;
extern f32 D_006D7C38;
extern f32 D_006D7C3C;
extern f32 D_006D7C40;
extern M2C_UNK D_006D7C70;
extern M2C_UNK D_006D7C78;
extern M2C_UNK D_006D7C80;
extern M2C_UNK D_006D7C88;
extern M2C_UNK D_006D7C98;
extern M2C_UNK D_006D7CB0;
extern M2C_UNK D_006D7CC8;
extern M2C_UNK D_006D7CD8;
extern M2C_UNK D_006D7CE8;
extern M2C_UNK D_006D7CF8;
extern M2C_UNK D_006D7D08;
extern M2C_UNK D_006D7D18;
extern M2C_UNK D_006D7D28;
extern M2C_UNK D_006D7D38;
extern M2C_UNK D_006D7D48;
extern M2C_UNK D_006D7D58;
extern M2C_UNK D_006D7D68;
extern M2C_UNK D_006D7D78;
extern M2C_UNK D_006D7D88;
extern M2C_UNK D_006D7D98;
extern M2C_UNK D_006D7DA8;
extern M2C_UNK D_006D7DB8;
extern M2C_UNK D_006D7DC8;
extern M2C_UNK D_006D7DD8;
extern M2C_UNK D_006D7DE8;
extern M2C_UNK D_006D7DF8;
extern M2C_UNK D_006D7E10;
extern M2C_UNK D_006D7E20;
extern M2C_UNK D_006D7E30;
extern M2C_UNK D_006D7E40;
extern M2C_UNK D_006D7E50;
extern M2C_UNK D_006D7E60;
extern M2C_UNK D_006D7E70;
extern M2C_UNK D_006D7E80;
extern M2C_UNK D_006D7E90;
extern M2C_UNK D_006D7EA0;
extern M2C_UNK D_006D7EB0;
extern M2C_UNK D_006D7EC0;
extern M2C_UNK D_006D7ED0;
extern M2C_UNK D_006D7EE0;
extern f32 D_006D7EEC;
extern f32 D_006D7EF0;
extern f32 D_006D7EF4;
extern f32 D_006D7EF8;
extern f32 D_006D7EFC;
extern f32 D_006D7F00;
extern f32 D_006D7F04;
extern f32 D_006D7F08;
extern f32 D_006D7F0C;
extern f32 D_006D7F10;
extern f32 D_006D7F14;
extern f32 D_006D7F18;
extern f32 D_006D7F1C;
extern f32 D_006D7F20;
extern f32 D_006D7F24;
extern f32 D_006D7F28;
extern f32 D_006D7F2C;
extern f32 D_006D7F30;
extern f32 D_006D7F34;
extern f32 D_006D7F38;
extern f32 D_006D7F3C;
extern f32 D_006D7F40;
extern f32 D_006D7F44;
extern f32 D_006D7F48;
extern f32 D_006D7F4C;
extern M2C_UNK D_006D7F78;
extern M2C_UNK D_006D7F80;
extern M2C_UNK D_006D7F88;
extern M2C_UNK D_006D7F90;
extern M2C_UNK D_006D7FA0;
extern M2C_UNK D_006D7FD0;
extern M2C_UNK D_006D7FD8;
extern M2C_UNK D_006D7FE0;
extern M2C_UNK D_006D7FE8;
extern M2C_UNK D_006D7FF0;
extern M2C_UNK D_006D7FF8;
extern M2C_UNK D_006D8000;
extern M2C_UNK D_006D8008;
extern M2C_UNK D_006D8010;
extern M2C_UNK D_006D8018;
extern M2C_UNK D_006D8020;
extern M2C_UNK D_006D8028;
extern M2C_UNK D_006D8030;
extern M2C_UNK D_006D8038;
extern f32 D_006D8040;
extern M2C_UNK D_006D8070;
extern M2C_UNK D_006D8078;
extern M2C_UNK D_006D8080;
extern M2C_UNK D_006D8088;
extern M2C_UNK D_006D8090;
extern M2C_UNK D_006D8098;
extern M2C_UNK D_006D80A0;
extern M2C_UNK D_006D80A8;
extern M2C_UNK D_006D80B0;
extern M2C_UNK D_006D80B8;
extern M2C_UNK D_006D80C0;
extern M2C_UNK D_006D80C8;
extern M2C_UNK D_006D80F8;
extern M2C_UNK D_006D8100;
extern M2C_UNK D_006D8108;
extern M2C_UNK D_006D8118;
extern M2C_UNK D_006D8120;
extern M2C_UNK D_006D8128;
extern M2C_UNK D_006D8138;
extern M2C_UNK D_006D8148;
extern M2C_UNK D_006D8158;
extern M2C_UNK D_006D8168;
extern M2C_UNK D_006D8178;
extern M2C_UNK D_006D8188;
extern M2C_UNK D_006D8198;
extern M2C_UNK D_006D81A8;
extern M2C_UNK D_006D81B8;
extern M2C_UNK D_006D81C8;
extern M2C_UNK D_006D81D8;
extern M2C_UNK D_006D81E8;
extern f32 D_006D81F4;
extern f32 D_006D81F8;
extern f32 D_006D81FC;
extern f32 D_006D8200;
extern f32 D_006D8204;
extern f32 D_006D8208;
extern f32 D_006D820C;
extern f32 D_006D8210;
extern f32 D_006D8214;
extern f32 D_006D8218;
extern f32 D_006D821C;
extern M2C_UNK D_006D9A80;
extern M2C_UNK D_006D9A88;
extern M2C_UNK D_006D9A90;
extern M2C_UNK D_006D9A98;
extern M2C_UNK D_006D9AA8;
extern M2C_UNK D_006D9AB8;
extern M2C_UNK D_006D9AC8;
extern M2C_UNK D_006D9AD0;
extern M2C_UNK D_006D9AD8;
extern M2C_UNK D_006D9AE8;
extern M2C_UNK D_006D9AF8;
extern M2C_UNK D_006D9B08;
extern M2C_UNK D_006D9B18;
extern M2C_UNK D_006D9B28;
extern M2C_UNK D_006D9B38;
extern M2C_UNK D_006D9B48;
extern M2C_UNK D_006D9B58;
extern M2C_UNK D_006D9B68;
extern M2C_UNK D_006D9B78;
extern M2C_UNK D_006D9B80;
extern M2C_UNK D_006D9B88;
extern M2C_UNK D_006D9B90;
extern M2C_UNK D_006D9B98;
extern M2C_UNK D_006D9BA0;
extern M2C_UNK D_006D9BA8;
extern M2C_UNK D_006D9BB0;
extern M2C_UNK D_006D9BB8;
extern M2C_UNK D_006D9BC8;
extern M2C_UNK D_006D9BD8;
extern M2C_UNK D_006D9BE8;
extern M2C_UNK D_006D9BF8;
extern M2C_UNK D_006D9C08;
extern M2C_UNK D_006D9C18;
extern M2C_UNK D_006D9C30;
extern M2C_UNK D_006D9C48;
extern M2C_UNK D_006D9C50;
extern M2C_UNK D_006D9C60;
extern M2C_UNK D_006D9C78;
extern M2C_UNK D_006D9C88;
extern M2C_UNK D_006D9C98;
extern M2C_UNK D_006D9CA0;
extern M2C_UNK D_006D9CA8;
extern M2C_UNK D_006D9CB8;
extern M2C_UNK D_006D9CC8;
extern M2C_UNK D_006D9CD8;
extern M2C_UNK D_006D9CE8;
extern M2C_UNK D_006D9CF8;
extern M2C_UNK D_006D9D08;
extern M2C_UNK D_006D9D18;
extern M2C_UNK D_006D9D28;
extern M2C_UNK D_006D9D38;
extern M2C_UNK D_006D9D48;
extern M2C_UNK D_006D9D58;
extern M2C_UNK D_006D9D68;
extern M2C_UNK D_006D9D78;
extern M2C_UNK D_006D9D88;
extern M2C_UNK D_006D9D98;
extern M2C_UNK D_006D9DB0;
extern M2C_UNK D_006D9DC0;
extern M2C_UNK D_006D9DD0;
extern f32 D_006D9DD8;
extern f32 D_006D9DDC;
extern f32 D_006D9DE0;
extern f32 D_006D9DE4;
extern f32 D_006D9DE8;
extern f32 D_006D9DEC;
extern f32 D_006D9DF0;
extern f32 D_006D9DF4;
extern f32 D_006D9DF8;
extern f32 D_006D9DFC;
extern f32 D_006D9E00;
extern f32 D_006D9E04;
extern f32 D_006D9E08;
extern f32 D_006D9E0C;
extern f32 D_006D9E10;
extern f32 D_006D9E14;
extern f32 D_006D9E18;
extern f32 D_006D9E1C;
extern M2C_UNK D_006DB288;
extern M2C_UNK D_006DB290;
extern M2C_UNK D_006DB298;
extern M2C_UNK D_006DB430;
extern M2C_UNK D_006DB440;
extern M2C_UNK D_006DB448;
extern M2C_UNK D_006DB450;
extern M2C_UNK D_006DB458;
extern M2C_UNK D_006DB490;
extern M2C_UNK D_006DB528;
extern M2C_UNK D_006DB538;
extern M2C_UNK D_006DB548;
extern M2C_UNK D_006DB558;
extern M2C_UNK D_006DB560;
extern M2C_UNK D_006DB570;
extern M2C_UNK D_006DB580;
extern M2C_UNK D_006DB590;
extern M2C_UNK D_006DB5B0;
extern M2C_UNK D_006DB5D0;
extern M2C_UNK D_006DB5F0;
extern M2C_UNK D_006DB610;
extern M2C_UNK D_006DB630;
extern M2C_UNK D_006DB640;
extern f32 D_006DB648;
extern M2C_UNK D_006DB680;
extern M2C_UNK D_006DB688;
extern M2C_UNK D_006DB690;
extern M2C_UNK D_006DB698;
extern M2C_UNK D_006DB6A8;
extern M2C_UNK D_006DB6B0;
extern M2C_UNK D_006DB6F0;
extern f32 D_006DB79C;
extern f32 D_006DB7A0;
extern f32 D_006DB7A4;
extern f32 D_006DB7A8;
extern f32 D_006DB7AC;
extern f32 D_006DB7B0;
extern f32 D_006DB7B4;
extern f32 D_006DB7B8;
extern f32 D_006DB7BC;
extern f32 D_006DB7C0;
extern f32 D_006DB7C4;
extern f32 D_006DB7C8;
extern f32 D_006DB7CC;
extern f32 D_006DB7D0;
extern f32 D_006DB7D4;
extern f32 D_006DB7D8;
extern f32 D_006DB7DC;
extern f32 D_006DB7E0;
extern f32 D_006DB7E4;
extern f32 D_006DB7E8;
extern M2C_UNK D_006DB7F0;
extern M2C_UNK D_006DB810;
extern M2C_UNK D_006DB828;
extern M2C_UNK D_006DB830;
extern f32 D_006DB834;
extern f32 D_006DB838;
extern M2C_UNK D_006DB8A0;
extern M2C_UNK D_006DB8B0;
extern M2C_UNK D_006DB8C0;
extern M2C_UNK D_006DB8C8;
extern M2C_UNK D_006DB8D0;
extern M2C_UNK D_006DB910;
extern M2C_UNK D_006DB930;
extern f32 D_006DB940;
extern f32 D_006DB944;
extern f32 D_006DB948;
extern f32 D_006DB94C;
extern f32 D_006DBA44;
extern M2C_UNK D_006DBA48;
extern M2C_UNK D_006DBA60;
extern M2C_UNK D_006DBA80;
extern M2C_UNK D_006DBAA0;
extern M2C_UNK D_006DBAC0;
extern M2C_UNK D_006DBAD0;
extern M2C_UNK D_006DBAD8;
extern M2C_UNK D_006DBAE8;
extern M2C_UNK D_006DBE28;
extern M2C_UNK D_006DBE38;
extern M2C_UNK D_006DBE48;
extern M2C_UNK D_006DBE50;
extern M2C_UNK D_006DBE58;
extern M2C_UNK D_006DBE70;
extern M2C_UNK D_006DBF60;
extern M2C_UNK D_006DC390;
extern M2C_UNK D_006DC3D0;
extern M2C_UNK D_006DC3D8;
extern M2C_UNK D_006DC3E0;
extern M2C_UNK D_006DC408;
extern f32 D_006DC498;
extern f32 D_006DC49C;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern s8 D_0072C7A0;
extern s8 D_00735B70;
extern s128 D_00735B80;
extern s128 D_00739FD0;
extern s128 D_00739FE0;
extern s128 D_00739FF0;
extern s128 D_0073A000;
extern s128 D_0073A010;
extern s128 D_0073A020;
extern s128 D_0073A030;
extern void *D_0073A050;
extern M2C_UNK D_0073A0A8;
extern M2C_UNK D_0073A0E4;
extern M2C_UNK D_0073A1B8;
extern s32 D_0073A1C8;
extern M2C_UNK D_00771798;
extern M2C_UNK D_00772900;

void func_001EE2D0(void **arg0, void *arg1) {
    ((void (*)()) M2C_FIELD(*arg0, M2C_UNK (**)(void *, s128, s128), 8))(arg0, ({ M2CBlk2 bv_t = *(M2CBlk2 *)(arg1); bv_t; }));
}
