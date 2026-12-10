#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 q[2]; } M2CBlk2;

s64 GetTimerSystemTime(void *);                     /* extern */
s64 __divdi3(s64, M2C_UNK);                         /* extern */
f32 dptofp(s32);                                    /* extern */
s32 fptodp(f32);                                    /* extern */
M2C_UNK func_001032FC(); /* extern */
M2C_UNK func_00103310();          /* extern */
M2C_UNK func_0015A63C();                   /* extern */
M2C_UNK func_0015C07C();             /* extern */
M2C_UNK func_0015C098(); /* extern */
M2C_UNK func_0015C0B4();              /* extern */
s32 func_0015C1E8();                                /* extern */
M2C_UNK func_0015DB9C();                   /* extern */
M2C_UNK func_0015DC24();                   /* extern */
M2C_UNK func_0015DC68();       /* extern */
void *func_001CEBC4();       /* extern */
s32 func_001CEC08();                                /* extern */
M2C_UNK func_001E45A0();                /* extern */
M2C_UNK func_001E71C0();                         /* extern */
M2C_UNK func_001E744C();                /* extern */
M2C_UNK func_001E7464();                /* extern */
M2C_UNK func_001E7470();                         /* extern */
M2C_UNK func_001E7510();                /* extern */
M2C_UNK func_001E7614();       /* extern */
M2C_UNK func_001E7708();                /* extern */
M2C_UNK func_001E825C();      /* extern */
M2C_UNK func_001E8380();                   /* extern */
s32 func_001E8BE8();       /* extern */
s32 func_001E8D68();            /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00202DE8();                    /* extern */
s128 *func_00207F78();                              /* extern */
s32 func_00207F84();                                /* extern */
M2C_UNK func_002083E8();             /* extern */
M2C_UNK func_002084F4();                            /* extern */
M2C_UNK func_00208554();                            /* extern */
M2C_UNK func_002085B4();          /* extern */
void **func_0020B130();                       /* extern */
M2C_UNK func_0020B498();           /* extern */
M2C_UNK func_0020B8F0();                   /* extern */
M2C_UNK func_0020B944();                         /* extern */
void *func_0020BA94();                              /* extern */
s32 func_0020BAE8();                          /* extern */
M2C_UNK func_0020BD78();        /* extern */
s32 func_00236674();                                /* extern */
s32 func_002366F0();                                /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236928();                                /* extern */
M2C_UNK func_0023C3D8();                 /* extern */
M2C_UNK func_0023C8D0();  /* extern */
void *func_00240118();                /* extern */
M2C_UNK func_00240674();                            /* extern */
s8 func_00244674(); /* extern */
s8 func_002446AC();       /* extern */
M2C_UNK func_00244708();                 /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK func_0024DA28();                   /* extern */
M2C_UNK func_0024DAC0();                   /* extern */
s32 func_0024DBAC();                       /* extern */
s32 func_0024DBD0();                       /* extern */
s32 func_0024DBEC();                       /* extern */
M2C_UNK func_0024DC54();                   /* extern */
s32 func_0024DC68();                       /* extern */
s32 func_00252B3C();       /* extern */
M2C_UNK func_00252B8C();                 /* extern */
M2C_UNK func_00252BC4(); /* extern */
s32 func_00252C18();                        /* extern */
M2C_UNK func_00252C38();                         /* extern */
s32 func_00252C70();    /* extern */
M2C_UNK func_00252CA4();               /* extern */
M2C_UNK func_00252CBC();               /* extern */
s32 func_00252CD8();                   /* extern */
M2C_UNK func_00252CF0();                /* extern */
void *func_00252D10();                      /* extern */
M2C_UNK func_00252D28();      /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_00253FBC();           /* extern */
M2C_UNK func_00254094();                    /* extern */
M2C_UNK func_002540E4(); /* extern */
M2C_UNK func_00254280();                         /* extern */
M2C_UNK func_00254560();                /* extern */
s32 func_0025BA90();                          /* extern */
void *func_0025C298();                      /* extern */
M2C_UNK func_00267F8C();              /* extern */
M2C_UNK func_0026AEEC();        /* extern */
M2C_UNK func_0026AFD8();         /* extern */
M2C_UNK func_0026B1C0();                         /* extern */
s32 func_0026CC60();                          /* extern */
M2C_UNK func_0026CCF0();                         /* extern */
M2C_UNK func_0026CDE0();                         /* extern */
M2C_UNK func_0026CF50();              /* extern */
M2C_UNK func_0026D030();                   /* extern */
M2C_UNK func_0026D0D0();                   /* extern */
s32 func_0026D120();                       /* extern */
s128 **func_0026D214();               /* extern */
M2C_UNK func_0026DD4C();                 /* extern */
M2C_UNK func_0026DDC8();                      /* extern */
M2C_UNK func_0026DF38(); /* extern */
M2C_UNK func_0026DF50();                      /* extern */
M2C_UNK func_0026DF68();                      /* extern */
M2C_UNK func_0026E704();              /* extern */
M2C_UNK func_0026E7D8();                   /* extern */
s32 func_0026E8D4();              /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0027242C(); /* extern */
M2C_UNK func_002725A8();                            /* extern */
M2C_UNK func_00275460(); /* extern */
M2C_UNK func_00276780();           /* extern */
M2C_UNK func_0027CE10();                         /* extern */
M2C_UNK func_0027F7FC();                /* extern */
void *func_0027F8CC();  /* extern */
s32 func_00280190();                     /* extern */
s32 func_00281870();                                /* extern */
s32 func_002818B8();                     /* extern */
s32 func_00281994();                             /* extern */
M2C_UNK func_002819FC();                         /* extern */
M2C_UNK func_0028419C();                            /* extern */
M2C_UNK func_00288498();   /* extern */
M2C_UNK func_00288530();                     /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A3D0(); /* extern */
s32 func_0028A53C();                     /* extern */
M2C_UNK func_0028A554();      /* extern */
M2C_UNK func_0028A820();         /* extern */
M2C_UNK func_0028ACAC();                         /* extern */
void func_00292470();                               /* extern */
s32 func_00292F10();                                /* extern */
s32 func_00292F1C();          /* extern */
s32 func_00292FBC();                        /* extern */
M2C_UNK func_002932F0();                      /* extern */
M2C_UNK func_00293330();            /* extern */
M2C_UNK func_00297710(); /* extern */
s32 func_0029C084();                                /* extern */
void func_0029CA0C();                               /* extern */
s32 func_0029DA0C();                                /* extern */
void func_0029E43C();                               /* extern */
void func_0029E6D4();                               /* extern */
void func_0029E7DC();                               /* extern */
void func_0029F068();                               /* extern */
void func_0029F848();                               /* extern */
void func_0029FA38();                               /* extern */
void func_002A0654();                               /* extern */
void func_002A0FEC();                               /* extern */
M2C_UNK func_002A36D4();                   /* extern */
M2C_UNK func_002A36FC();          /* extern */
f32 func_002A3AE4();              /* extern */
M2C_UNK func_002A4760();                   /* extern */
M2C_UNK func_002A51E4();                   /* extern */
M2C_UNK func_002A73B4();                   /* extern */
M2C_UNK func_002A7AF8();                   /* extern */
M2C_UNK func_002A7B3C();                   /* extern */
M2C_UNK func_002A7B54();                   /* extern */
s32 func_002A7B6C();                       /* extern */
s32 func_002A7B78();                       /* extern */
M2C_UNK func_002A7CF0();                      /* extern */
M2C_UNK func_002A7F08();                   /* extern */
M2C_UNK func_002A81D4();                /* extern */
M2C_UNK func_002A8238();    /* extern */
M2C_UNK func_002A8298();            /* extern */
M2C_UNK func_002A8870();                   /* extern */
M2C_UNK func_002A88C0();       /* extern */
M2C_UNK func_002A8930();                  /* extern */
M2C_UNK func_002A8988();       /* extern */
M2C_UNK func_002A89A0();      /* extern */
M2C_UNK func_002A89E8();             /* extern */
M2C_UNK func_002A8A74();                   /* extern */
M2C_UNK func_002A8D84();                   /* extern */
M2C_UNK func_002A8DF4(); /* extern */
void *func_002A8F60();             /* extern */
void *func_002A8FFC();             /* extern */
M2C_UNK func_002A9084();          /* extern */
void *func_002A91D8();             /* extern */
M2C_UNK func_002A982C();                   /* extern */
M2C_UNK func_002A9F04();                   /* extern */
M2C_UNK func_002ABCA0();         /* extern */
M2C_UNK func_002AC168();                   /* extern */
M2C_UNK func_002ACF88();                   /* extern */
M2C_UNK func_002AEAD4();                   /* extern */
M2C_UNK func_002AF228();                   /* extern */
M2C_UNK func_002B0108();       /* extern */
M2C_UNK func_002B0810(); /* extern */
M2C_UNK func_002B1238();                /* extern */
M2C_UNK func_002B18D8(); /* extern */
M2C_UNK func_002B19B8();                /* extern */
M2C_UNK func_002B20AC();                         /* extern */
M2C_UNK func_002B3630();                   /* extern */
M2C_UNK func_002B44C4();                 /* extern */
M2C_UNK func_002B450C();                 /* extern */
M2C_UNK func_002B4904();            /* extern */
M2C_UNK func_002B6294();                   /* extern */
M2C_UNK func_002B6974();                   /* extern */
M2C_UNK func_002B8354();         /* extern */
M2C_UNK func_002D99EC();                            /* extern */
void *func_00359E74();               /* extern */
M2C_UNK func_0035AB88();              /* extern */
s32 func_0035E404();                          /* extern */
M2C_UNK func_0035E474();                    /* extern */
M2C_UNK func_0035E4AC();                         /* extern */
M2C_UNK func_0035E5FC();                /* extern */
M2C_UNK func_0035E678();                    /* extern */
s32 func_00362178();              /* extern */
s32 func_00362A4C();                    /* extern */
M2C_UNK func_00362C1C();                         /* extern */
M2C_UNK func_00362C94();                         /* extern */
M2C_UNK func_00362D14();                /* extern */
M2C_UNK func_00363028();                         /* extern */
M2C_UNK func_003679A4();                    /* extern */
M2C_UNK func_0036825C();                         /* extern */
s32 func_0036A2D8();                  /* extern */
s32 func_0036A4B8();                        /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0037093C();         /* extern */
s32 func_003713F8();         /* extern */
M2C_UNK func_003714A0(); /* extern */
M2C_UNK func_003714F4(); /* extern */
s32 func_0038AA78();                  /* extern */
M2C_UNK func_0038BE4C(M2C_UNK *, void (*)());       /* extern */
M2C_UNK func_0038BE60(M2C_UNK *, void (*)());       /* extern */
f32 func_0038BEB0();        /* extern */
f32 func_0038BEC8();    /* extern */
M2C_UNK func_0038C16C();                   /* extern */
M2C_UNK func_0038C1A0(); /* extern */
M2C_UNK func_0038C444();          /* extern */
M2C_UNK func_0038C44C(); /* extern */
M2C_UNK func_0038C618();         /* extern */
M2C_UNK func_0038C638();                   /* extern */
M2C_UNK func_0038D280();                   /* extern */
M2C_UNK func_0038D2DC();              /* extern */
M2C_UNK func_0038D610();          /* extern */
M2C_UNK func_0038D9CC();          /* extern */
M2C_UNK func_0038DA38();     /* extern */
M2C_UNK func_0038DA5C();          /* extern */
M2C_UNK func_0038DAC8();     /* extern */
M2C_UNK func_0038DB5C();         /* extern */
M2C_UNK func_0038DBF8();     /* extern */
M2C_UNK func_0038DC78(); /* extern */
M2C_UNK func_0038DE20();          /* extern */
M2C_UNK func_0038DEB0(); /* extern */
M2C_UNK func_0038E0F4();          /* extern */
M2C_UNK func_0038E2E8();     /* extern */
M2C_UNK func_0038E364();              /* extern */
s32 func_0038E408();               /* extern */
s32 func_0038E4BC();               /* extern */
M2C_UNK func_0038EBB8();         /* extern */
M2C_UNK func_0038EC34(); /* extern */
s128 func_0038EE1C();        /* extern */
M2C_UNK func_0038EFC8();              /* extern */
M2C_UNK func_0038F10C();              /* extern */
M2C_UNK func_0038F5D4();         /* extern */
M2C_UNK func_0038F998();    /* extern */
s32 func_0038FCC4(); /* extern */
s32 func_003AFB68();                    /* extern */
M2C_UNK func_003AFC08();                      /* extern */
s32 func_003AFE00();                     /* extern */
s32 func_003B0AA8();              /* extern */
M2C_UNK func_003B11D0(); /* extern */
s32 func_003B1230();                        /* extern */
s32 func_003B1248();           /* extern */
M2C_UNK func_003B76D0();                    /* extern */
void *func_003B7740();                  /* extern */
M2C_UNK func_003B7798();                    /* extern */
s32 func_003B7A00();         /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0041A3D8();                      /* extern */
M2C_UNK *func_0041B800(); /* extern */
s32 func_0041D2F8();                             /* extern */
s32 func_0041D548();                             /* extern */
s32 func_00423E88();                        /* extern */
s32 func_00428B40();                             /* extern */
M2C_UNK func_00428C18();                        /* extern */
M2C_UNK func_0042BDA0();   /* extern */
M2C_UNK func_00441F40(); /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C();             /* extern */
f32 func_0044BD5C();                       /* extern */
s128 func_0044BD80(); /* extern */
M2C_UNK func_0044BDCC();     /* extern */
M2C_UNK func_00498A38();                     /* extern */
M2C_UNK func_004C28E8();           /* extern */
M2C_UNK *func_004D259C();                           /* extern */
void *func_004F05E8();                       /* extern */
M2C_UNK func_00523C44();     /* extern */
s32 func_005254DC();                         /* extern */
s32 func_0052555C();                         /* extern */
s32 func_005255DC();                         /* extern */
s32 func_0052565C();                         /* extern */
s32 func_005256DC();                         /* extern */
M2C_UNK func_0052575C();                     /* extern */
M2C_UNK func_005257DC();                     /* extern */
M2C_UNK func_0052585C();                     /* extern */
M2C_UNK func_00525EE8(); /* extern */
M2C_UNK func_005280E4();                   /* extern */
M2C_UNK func_00528100();                   /* extern */
M2C_UNK func_00528524();                   /* extern */
M2C_UNK func_0052A338();                     /* extern */
M2C_UNK func_0052A418(); /* extern */
M2C_UNK func_0052A51C();                      /* extern */
M2C_UNK func_0052A978();           /* extern */
M2C_UNK func_00536054();                   /* extern */
M2C_UNK func_005362E4();              /* extern */
M2C_UNK func_00536344();                   /* extern */
M2C_UNK func_005363A0();                   /* extern */
M2C_UNK func_00536558();                   /* extern */
M2C_UNK func_005366C8();     /* extern */
M2C_UNK func_00536760();                   /* extern */
M2C_UNK func_00536990();          /* extern */
M2C_UNK func_00536AF0();          /* extern */
M2C_UNK func_00536D48();        /* extern */
M2C_UNK func_00536F1C();          /* extern */
M2C_UNK func_00537140();                   /* extern */
M2C_UNK func_00537360();          /* extern */
M2C_UNK func_00537B48();                   /* extern */
M2C_UNK func_00537CAC();              /* extern */
M2C_UNK func_00537E90();                   /* extern */
M2C_UNK func_00537FDC();         /* extern */
M2C_UNK func_005383EC();                   /* extern */
M2C_UNK func_00538558();         /* extern */
M2C_UNK func_00538778();                   /* extern */
M2C_UNK func_0053894C();                   /* extern */
M2C_UNK func_00538AE0();         /* extern */
M2C_UNK func_00539094();     /* extern */
M2C_UNK func_005391A4();              /* extern */
M2C_UNK func_0053937C();                   /* extern */
M2C_UNK func_005399F8();         /* extern */
M2C_UNK func_0053A288();              /* extern */
M2C_UNK func_0053A330();              /* extern */
M2C_UNK func_0053A520();              /* extern */
M2C_UNK func_0053D59C();                   /* extern */
M2C_UNK sprintf(s128 *, M2C_UNK *, void *, s32);    /* extern */
M2C_UNK strcat(s128 *, M2C_UNK *);                  /* extern */
s32 strcmp(M2C_UNK *, s128 *, s128, s128);          /* extern */
M2C_UNK strcpy(s128 *, s128 *);                     /* extern */
s32 strlen(s128 *);                                 /* extern */
void func_00295870();                     /* static */
void func_00295A58();                     /* static */
void func_00296C8C();                     /* static */
void func_0029A2B8();                     /* static */
void func_0029FFB0();                               /* static */
void func_002A0F80();                               /* static */
void func_002A2438();                  /* static */
void func_002A2FD8();                  /* static */
s32 func_002A3B4C();                   /* static */
s32 func_002A3C4C();                   /* static */
s32 func_002A3EF4();                   /* static */
void func_002A4004();                  /* static */
void func_002A40E0();                  /* static */
void func_002A41D0();                  /* static */
void func_002A448C();                  /* static */
void func_002A5CD0();                  /* static */
void func_002A8B74();                  /* static */
extern f32 D_00635488;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern M2C_UNK *D_0063F90C;
extern u8 D_00647930;
extern void *D_00649434;
extern s32 D_0064943C;
extern s32 D_0064968C;
extern M2C_UNK D_006496F8;
extern s32 D_006496FC;
extern s32 D_00649910;
extern s32 D_006499AC;
extern s32 D_006499C0;
extern s32 D_00649D60;
extern u32 D_00649DC4;
extern s32 D_00691FD4;
extern s32 D_00691FE0;
extern s8 D_00691FE4;
extern M2C_UNK *D_00691FF0;
extern M2C_UNK *D_00691FF4;
extern M2C_UNK *D_00691FF8;
extern M2C_UNK *D_00691FFC;
extern M2C_UNK *D_00692000;
extern M2C_UNK *D_00692004;
extern M2C_UNK *D_00692008;
extern M2C_UNK D_00692010;
extern M2C_UNK *D_00692020;
extern M2C_UNK *D_00692024;
extern M2C_UNK *D_00692028;
extern M2C_UNK *D_0069202C;
extern M2C_UNK D_00692030;
extern M2C_UNK D_006920C0;
extern M2C_UNK D_00692288;
extern M2C_UNK D_00692380;
extern M2C_UNK D_00692390;
extern M2C_UNK D_006923A0;
extern M2C_UNK D_006924E8;
extern M2C_UNK D_00692560;
extern u8 D_00692564;
extern M2C_UNK D_00692570;
extern s32 D_00692590;
extern s32 D_00692598;
extern s32 D_006925A0;
extern M2C_UNK *D_006925A4;
extern M2C_UNK *D_006925A8;
extern M2C_UNK *D_006925AC;
extern M2C_UNK *D_006925B0;
extern M2C_UNK *D_006925B4;
extern s32 D_006925C0;
extern M2C_UNK D_006925C8;
extern u8 D_006925CC;
extern s32 D_006925D0;
extern M2C_UNK *D_006925D4;
extern M2C_UNK *D_006925DC;
extern M2C_UNK *D_006925E0;
extern M2C_UNK *D_006925E4;
extern M2C_UNK *D_006925E8;
extern M2C_UNK *D_006925EC;
extern M2C_UNK *D_006925F0;
extern M2C_UNK *D_006925F4;
extern M2C_UNK *D_006925F8;
extern M2C_UNK *D_006925FC;
extern M2C_UNK *D_00692600;
extern M2C_UNK *D_00692604;
extern M2C_UNK *D_00692608;
extern M2C_UNK *D_0069260C;
extern M2C_UNK D_00692618;
extern M2C_UNK D_00692638;
extern M2C_UNK *D_0069266C;
extern s32 D_006981A8;
extern s32 D_006981D8;
extern M2C_UNK D_00699D38;
extern M2C_UNK *D_006A3318;
extern M2C_UNK *D_006A331C;
extern M2C_UNK *D_006A3320;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5C10;
extern M2C_UNK *D_006AE478;
extern M2C_UNK *D_006AE47C;
extern M2C_UNK D_006AF9F0;
extern M2C_UNK D_006AFA08;
extern M2C_UNK D_006AFA38;
extern M2C_UNK *D_006AFA90;
extern M2C_UNK *D_006AFAD0;
extern M2C_UNK *D_006AFAD4;
extern M2C_UNK D_006AFB30;
extern M2C_UNK D_006AFB48;
extern M2C_UNK D_006AFB60;
extern M2C_UNK D_006AFE80;
extern M2C_UNK D_006AFEA0;
extern M2C_UNK D_006AFED8;
extern M2C_UNK D_006AFEF0;
extern M2C_UNK D_006AFF20;
extern M2C_UNK D_006AFF68;
extern M2C_UNK D_006AFF80;
extern M2C_UNK D_006AFF98;
extern M2C_UNK D_006AFFB0;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006AFFE0;
extern M2C_UNK D_006EF4B8;
extern M2C_UNK D_006EF4C8;
extern M2C_UNK D_006EF4D0;
extern s128 *D_006EF5B0;
extern s128 *D_006EF630;
extern M2C_UNK D_006EF938;
extern M2C_UNK D_006EF940;
extern f32 D_006EF94C;
extern f32 D_006EF950;
extern M2C_UNK D_006EF970;
extern M2C_UNK D_006EFF60;
extern M2C_UNK D_006EFF80;
extern M2C_UNK D_006EFF88;
extern M2C_UNK D_006EFF90;
extern M2C_UNK D_006EFFA0;
extern M2C_UNK D_006EFFA8;
extern f32 D_006EFFB0;
extern M2C_UNK D_006F0430;
extern s128 D_006F04C8;
extern M2C_UNK D_006F0588;
extern f32 D_006F0988;
extern f32 D_006F098C;
extern s128 D_006F0A70;
extern f32 D_006F0A80;
extern s128 D_006F0A88;
extern s128 D_006F0AC0;
extern s128 D_006F0AD0;
extern M2C_UNK D_006F0AE8;
extern M2C_UNK D_006F0AF0;
extern M2C_UNK D_006F0B00;
extern s128 D_006F0B08;
extern s128 D_006F0B18;
extern s128 D_006F0B30;
extern s128 D_006F0B48;
extern M2C_UNK D_006F0B68;
extern f32 D_006F0B80;
extern f32 D_006F0B84;
extern f32 D_006F0B88;
extern f32 D_006F0B8C;
extern f32 D_006F0B90;
extern f32 D_006F0B94;
extern M2C_UNK D_006F0B98;
extern f32 D_006F0BAC;
extern f32 D_006F0BB0;
extern f32 D_006F0BB4;
extern s128 D_006F0BB8;
extern f32 D_006F0BD0;
extern f32 D_006F0BD4;
extern f32 D_006F0BD8;
extern f32 D_006F0BDC;
extern M2C_UNK D_006F0BE0;
extern f32 D_006F0BF4;
extern f32 D_006F0BF8;
extern M2C_UNK D_006F0C00;
extern M2C_UNK D_006F0C10;
extern M2C_UNK D_006F0C20;
extern M2C_UNK D_006F0C28;
extern f32 D_006F0C40;
extern f32 D_006F0C44;
extern f32 D_006F0C48;
extern s128 D_006F0C50;
extern M2C_UNK D_006F0C70;
extern f32 D_006F0C78;
extern f32 D_006F0C7C;
extern f32 D_006F0C80;
extern f32 D_006F0C84;
extern f32 D_006F0C88;
extern f32 D_006F0C8C;
extern f32 D_006F0C90;
extern f32 D_006F0C94;
extern M2C_UNK D_006F0C98;
extern f32 D_006F0C9C;
extern f32 D_006F0CA0;
extern M2C_UNK D_006F0D90;
extern s128 D_006F0DB8;
extern s128 D_006F0DC8;
extern s128 D_006F0DD0;
extern s128 D_006F0DE0;
extern f32 D_006F0DF4;
extern f32 D_006F0DF8;
extern f32 D_006F0DFC;
extern f32 D_006F0E00;
extern f32 D_006F0E04;
extern f32 D_006F0E08;
extern f32 D_006F0E0C;
extern f32 D_006F0E10;
extern f32 D_006F0E14;
extern f32 D_006F0E18;
extern f32 D_006F0E1C;
extern f32 D_006F0E20;
extern M2C_UNK D_006F0E28;
extern s128 D_006F0E30;
extern s128 D_006F0E48;
extern f32 D_006F0E5C;
extern f32 D_006F0E60;
extern f32 D_006F0E64;
extern f32 D_006F0E68;
extern f32 D_006F0E6C;
extern f32 D_006F0E70;
extern f32 D_006F0E74;
extern f32 D_006F0E78;
extern f32 D_006F0E7C;
extern f32 D_006F0E80;
extern s128 D_006F0E88;
extern f32 D_006F0EA0;
extern f32 D_006F0EA4;
extern f32 D_006F0EA8;
extern f32 D_006F0EAC;
extern f32 D_006F0EB0;
extern f32 D_006F0EB4;
extern f32 D_006F0EB8;
extern f32 D_006F0EBC;
extern f32 D_006F0EC0;
extern M2C_UNK D_006F0EC8;
extern s128 D_006F0ED0;
extern s128 D_006F0ED8;
extern f32 D_006F0EE8;
extern f32 D_006F0EEC;
extern f32 D_006F0EF0;
extern f32 D_006F0EF4;
extern f32 D_006F0EF8;
extern f32 D_006F0EFC;
extern f32 D_006F0F00;
extern f32 D_006F0F04;
extern M2C_UNK D_006F10F8;
extern M2C_UNK D_006F1100;
extern s128 D_006F1108;
extern s128 D_006F1128;
extern M2C_UNK D_006F1148;
extern M2C_UNK D_006F1158;
extern s128 D_006F1160;
extern s128 D_006F1168;
extern f32 D_006F116C;
extern s128 D_006F1170;
extern s128 D_006F1190;
extern f32 D_006F11A8;
extern f32 D_006F11AC;
extern s128 D_006F11B0;
extern s128 D_006F11C0;
extern f32 D_006F11D4;
extern f32 D_006F11D8;
extern f32 D_006F11DC;
extern s128 D_006F1228;
extern s128 D_006F1238;
extern M2C_UNK D_006F1400;
extern M2C_UNK D_006F1418;
extern M2C_UNK D_006F14C0;
extern M2C_UNK D_006F1550;
extern M2C_UNK D_006F19C0;
extern s128 D_006F19C8;
extern s128 D_006F25A0;
extern M2C_UNK D_006F2600;
extern M2C_UNK D_006F2620;
extern M2C_UNK D_006F2E70;
extern M2C_UNK D_006F2E90;
extern M2C_UNK D_006F2EB0;
extern M2C_UNK D_006F2ED0;
extern M2C_UNK D_006F2EE0;
extern M2C_UNK D_006F2EF0;
extern s128 D_006F2F00;
extern f32 D_006F2F10;
extern f32 D_006F2F14;
extern f32 D_006F2F18;
extern f32 D_006F2F1C;
extern f32 D_006F2F20;
extern M2C_UNK D_006F2F28;
extern M2C_UNK D_006F2F30;
extern M2C_UNK D_006F2F40;
extern M2C_UNK D_006F2F48;
extern s128 D_006F2F50;
extern s128 D_006F2F58;
extern M2C_UNK D_006F2F60;
extern s128 D_006F2F68;
extern s128 D_006F2F78;
extern s128 D_006F2F88;
extern s128 D_006F2F90;
extern f32 D_006F2F9C;
extern f32 D_006F2FA0;
extern M2C_UNK D_006F3090;
extern f32 D_006F30B0;
extern f32 D_006F30B4;
extern f32 D_006F30B8;
extern f32 D_006F30BC;
extern f32 D_006F30C0;
extern f32 D_006F30C4;
extern f32 D_006F30C8;
extern f32 D_006F30CC;
extern f32 D_006F30D0;
extern f32 D_006F30D4;
extern f32 D_006F30D8;
extern f32 D_006F30DC;
extern f32 D_006F30E0;
extern f32 D_006F30E4;
extern f32 D_006F30E8;
extern f32 D_006F30EC;
extern f32 D_006F30F0;
extern f32 D_006F30F4;
extern M2C_UNK D_006F3250;
extern M2C_UNK D_006F3270;
extern M2C_UNK D_006F3290;
extern M2C_UNK D_006F32B0;
extern f32 D_006F32B4;
extern M2C_UNK D_006F3410;
extern f32 D_006F3430;
extern f32 D_006F3434;
extern f32 D_006F3438;
extern f32 D_006F343C;
extern s128 D_006F3440;
extern s128 D_006F3460;
extern s128 D_006F3480;
extern f32 D_006F34A0;
extern f32 D_006F34A8;
extern f32 D_006F34AC;
extern M2C_UNK D_006F34D0;
extern M2C_UNK D_006F34F0;
extern M2C_UNK D_006F3510;
extern M2C_UNK D_006F3530;
extern M2C_UNK D_006F3550;
extern M2C_UNK D_006F3570;
extern f32 D_006F3590;
extern f32 D_006F3594;
extern f32 D_006F3598;
extern f32 D_006F359C;
extern f32 D_006F35A0;
extern M2C_UNK D_006F35B0;
extern f32 D_006F35F0;
extern f32 D_006F35F4;
extern f32 D_006F35F8;
extern f32 D_006F35FC;
extern f32 D_006F3600;
extern M2C_UNK D_006F38C0;
extern M2C_UNK D_006F38E0;
extern f32 D_006F3920;
extern f32 D_006F3924;
extern f32 D_006F3928;
extern f32 D_006F392C;
extern M2C_UNK D_006F3938;
extern M2C_UNK D_006F3940;
extern M2C_UNK D_006F3950;
extern s128 D_006F3960;
extern M2C_UNK D_006F3970;
extern M2C_UNK D_006F3980;
extern M2C_UNK D_006F3990;
extern M2C_UNK D_006F39A0;
extern M2C_UNK D_006F39A8;
extern f32 D_006F39B4;
extern f32 D_006F39B8;
extern f32 D_006F39BC;
extern M2C_UNK D_006F4668;
extern M2C_UNK D_006F4670;
extern s128 D_006F4680;
extern s128 D_006F4690;
extern s128 D_006F46A0;
extern s128 D_006F46A8;
extern s128 D_006F46B0;
extern s128 D_006F46C0;
extern s128 D_006F46C8;
extern s128 D_006F46D8;
extern s128 D_006F46E0;
extern s128 D_006F46E8;
extern s128 D_006F46F8;
extern s128 D_006F4710;
extern s128 D_006F4718;
extern s128 D_006F4720;
extern s128 D_006F4728;
extern s128 D_006F4738;
extern s128 D_006F4748;
extern s128 D_006F4758;
extern s128 D_006F4768;
extern M2C_UNK D_006F4778;
extern M2C_UNK D_006F4788;
extern M2C_UNK D_006F4798;
extern M2C_UNK D_006F47A8;
extern s128 D_006F47B8;
extern s128 D_006F47C0;
extern s128 D_006F47C8;
extern s128 D_006F47D0;
extern s128 D_006F47D8;
extern s128 D_006F47E0;
extern s128 D_006F47E8;
extern M2C_UNK D_006F47F0;
extern M2C_UNK D_006F4800;
extern f32 D_006F4814;
extern f32 D_006F4818;
extern f32 D_006F481C;
extern f32 D_006F4820;
extern f32 D_006F4824;
extern f32 D_006F4828;
extern f32 D_006F482C;
extern f32 D_006F4830;
extern f32 D_006F4834;
extern f32 D_006F4838;
extern f32 D_006F483C;
extern f32 D_006F4840;
extern f32 D_006F4844;
extern f32 D_006F4848;
extern f32 D_006F484C;
extern f32 D_006F4850;
extern M2C_UNK D_006F4860;
extern M2C_UNK D_006F4880;
extern M2C_UNK D_006F48A0;
extern M2C_UNK D_006F48C0;
extern M2C_UNK D_006F48E0;
extern M2C_UNK D_006F4900;
extern M2C_UNK D_006F4920;
extern M2C_UNK D_006F4940;
extern M2C_UNK D_006F4960;
extern M2C_UNK D_006F4980;
extern M2C_UNK D_006F49A0;
extern M2C_UNK D_006F49C0;
extern M2C_UNK D_006F49E0;
extern M2C_UNK D_006F4A00;
extern M2C_UNK D_006F4A20;
extern M2C_UNK D_006F4A40;
extern M2C_UNK D_006F4A60;
extern M2C_UNK D_006F4A80;
extern M2C_UNK D_006F4AA0;
extern M2C_UNK D_006F4AA8;
extern M2C_UNK D_006F4AB8;
extern M2C_UNK D_006F4AC0;
extern M2C_UNK D_006F4AC8;
extern M2C_UNK32 D_006F4AD0;
extern f32 D_006F4AD4;
extern M2C_UNK D_006F4EB0;
extern M2C_UNK D_006F4ED0;
extern M2C_UNK D_006F4EF0;
extern M2C_UNK D_006F4F30;
extern M2C_UNK D_006F4F70;
extern M2C_UNK D_006F4F90;
extern M2C_UNK D_006F4FB0;
extern M2C_UNK D_006F4FD0;
extern M2C_UNK D_006F4FF0;
extern M2C_UNK D_006F5010;
extern M2C_UNK D_006F5030;
extern M2C_UNK D_006F5050;
extern M2C_UNK D_006F5070;
extern M2C_UNK D_006F5090;
extern M2C_UNK D_006F50B0;
extern M2C_UNK D_006F50D0;
extern f32 D_006F50F0;
extern f32 D_006F50F4;
extern f32 D_006F50F8;
extern M2C_UNK D_006F5100;
extern f32 D_006F5120;
extern f32 D_006F5124;
extern f32 D_006F5128;
extern M2C_UNK D_006F5130;
extern M2C_UNK D_006F5150;
extern M2C_UNK D_006F5170;
extern f32 D_006F5190;
extern f32 D_006F5194;
extern f32 D_006F5198;
extern M2C_UNK D_006F51A0;
extern M2C_UNK D_006F51C0;
extern M2C_UNK D_006F51E0;
extern f32 D_006F5200;
extern f32 D_006F5204;
extern f32 D_006F5208;
extern M2C_UNK D_006F5DA0;
extern M2C_UNK D_006F5DC0;
extern M2C_UNK D_006F5DE0;
extern M2C_UNK D_006F5E00;
extern M2C_UNK D_006F5E20;
extern M2C_UNK D_006F5E40;
extern M2C_UNK D_006F5E60;
extern M2C_UNK D_006F5E80;
extern M2C_UNK D_006F5EA0;
extern M2C_UNK D_006F5EC0;
extern M2C_UNK D_006F5EE0;
extern M2C_UNK D_006F5F00;
extern M2C_UNK D_006F5F20;
extern M2C_UNK D_006F5F40;
extern M2C_UNK D_006F5F60;
extern M2C_UNK D_006F5F80;
extern M2C_UNK D_006F5FA0;
extern M2C_UNK D_006F5FC0;
extern s128 D_006F5FE0;
extern s128 D_006F5FF0;
extern s128 D_006F6000;
extern s128 D_006F6010;
extern s128 D_006F6020;
extern s128 D_006F6030;
extern s128 D_006F6040;
extern s128 D_006F6050;
extern s128 D_006F6060;
extern s128 D_006F6070;
extern s128 D_006F6080;
extern s128 D_006F6090;
extern s128 D_006F60A0;
extern M2C_UNK D_006F60B0;
extern M2C_UNK D_006F60C0;
extern s128 D_006F60D0;
extern s128 D_006F60E0;
extern s128 D_006F60F0;
extern s128 D_006F6100;
extern s128 D_006F6110;
extern s128 D_006F6120;
extern s128 D_006F6130;
extern s128 D_006F6140;
extern s128 D_006F6150;
extern s128 D_006F6160;
extern s128 D_006F6170;
extern s128 D_006F6188;
extern s128 D_006F61A0;
extern s128 D_006F61B8;
extern s128 D_006F61D0;
extern s128 D_006F61E0;
extern s128 D_006F61F0;
extern s128 D_006F6208;
extern s128 D_006F6220;
extern s128 D_006F6230;
extern s128 D_006F6240;
extern s128 D_006F6250;
extern s64 D_006F6260;
extern s64 D_006F6268;
extern f32 D_006F6270;
extern f32 D_006F6274;
extern f32 D_006F6278;
extern f32 D_006F627C;
extern f32 D_006F6280;
extern f32 D_006F6284;
extern f32 D_006F6288;
extern f32 D_006F628C;
extern f32 D_006F6290;
extern f32 D_006F6298;
extern f32 D_006F62BC;
extern f32 D_006F62C0;
extern f32 D_006F62C4;
extern s128 D_006F63F0;
extern s128 D_006F6408;
extern s128 D_006F6420;
extern f32 D_006F6430;
extern f32 D_006F6434;
extern f32 D_006F6438;
extern f32 D_006F643C;
extern s8 D_0073FCD0;
extern M2C_UNK D_0073FD10;
extern s128 D_0073FD30;
extern s128 D_0073FD40;
extern s128 D_0073FD50;
extern M2C_UNK D_0073FD60;
extern s32 D_0073FDD0;
extern s8 D_0073FE44;
extern f32 D_0073FE48;
extern f32 D_0073FE64;
extern f32 D_0073FE68;
extern f32 D_0073FE6C;
extern f32 D_0073FE70;
extern f32 D_0073FE74;
extern f32 D_0073FE78;
extern u8 D_0073FE7C;
extern u8 D_0073FE7D;
extern u8 D_0073FE7E;
extern f32 D_0073FE80;
extern u8 D_0073FE84;
extern u8 D_0073FE85;
extern M2C_UNK D_0073FE94;
extern u8 D_0073FE9C;
extern f32 D_0073FEA0;
extern f32 D_0073FEA4;
extern f32 D_0073FEA8;
extern f32 D_0073FEAC;
extern f32 D_0073FEB0;
extern f32 D_0073FEB4;
extern f32 D_0073FEC8;
extern f32 D_0073FECC;
extern M2C_UNK D_00772728;

void func_00292988(void) {
    D_0073FDD0 = func_00362178(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_006EFF60); bv_t; }));
    func_0038BE60(&D_00692010, func_00292470);
}
