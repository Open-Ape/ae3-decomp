#include "common.h"
#include "m2c_macros.h"

s64 GetTimerSystemTime();                           /* extern */
f32 dptofp(s32);                                    /* extern */
s32 fptodp(f32);                                    /* extern */
M2C_UNK free(void *);                               /* extern */
M2C_UNK func_0015A7C0();                         /* extern */
M2C_UNK func_0015A830();                         /* extern */
M2C_UNK func_0015A8A0();                         /* extern */
M2C_UNK func_0015A910();                         /* extern */
M2C_UNK func_0015A9F0();                         /* extern */
M2C_UNK func_001656E8();                     /* extern */
s32 func_001DA880();      /* extern */
s32 func_001DAF20();    /* extern */
s32 func_001DB6A4();                /* extern */
M2C_UNK func_001DB798();                    /* extern */
M2C_UNK func_001E4A64(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK, f32, f32, f32, f32, f32); /* extern */
M2C_UNK func_001E4BC4(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK, f32, f32, f32, f32, f32); /* extern */
M2C_UNK func_001E744C(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK); /* extern */
M2C_UNK func_001E7464(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK); /* extern */
M2C_UNK func_001E7614(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), s128, M2C_UNK); /* extern */
M2C_UNK func_001E7708(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), s128); /* extern */
s32 func_001E8BE8();          /* extern */
M2C_UNK func_001F0268(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK)); /* extern */
M2C_UNK func_00202CD4();                            /* extern */
M2C_UNK func_00202DE8();                    /* extern */
M2C_UNK func_00203460();             /* extern */
M2C_UNK func_00207F90();                      /* extern */
M2C_UNK func_002085B4();                      /* extern */
M2C_UNK func_0020AD90(); /* extern */
M2C_UNK func_0020AE70();  /* extern */
M2C_UNK func_0020AF68();                      /* extern */
M2C_UNK func_0020B0E4();                         /* extern */
void **func_0020B130();           /* extern */
M2C_UNK func_0020B498();                 /* extern */
M2C_UNK func_0020B8F0();                         /* extern */
M2C_UNK func_0020B944();                         /* extern */
s32 func_0020BAE8();                          /* extern */
M2C_UNK func_0020BC3C();       /* extern */
M2C_UNK func_0020BD78(); /* extern */
s32 func_0020C3F8();      /* extern */
M2C_UNK func_0021AEC0();    /* extern */
s32 func_0022051C();                    /* extern */
void **func_00221644();                             /* extern */
M2C_UNK func_00221BC8();                      /* extern */
s32 func_00221CF4();                          /* extern */
M2C_UNK func_0022D2B4();             /* extern */
s32 func_00236674();                                /* extern */
s32 func_0023C168();                    /* extern */
M2C_UNK func_0023C3D8();                    /* extern */
M2C_UNK func_0023C898();                    /* extern */
f32 func_0023CAE8();                    /* extern */
s32 func_0023CE90();                            /* extern */
void *func_00240118();                  /* extern */
M2C_UNK func_002402CC();                            /* extern */
M2C_UNK func_002478EC();                   /* extern */
M2C_UNK func_00247C1C(); /* extern */
M2C_UNK func_0024B820();          /* extern */
M2C_UNK func_0024B828();                   /* extern */
M2C_UNK func_0024CF88();              /* extern */
M2C_UNK func_0024D030(); /* extern */
s32 func_00252B3C(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK *, s32, M2C_UNK); /* extern */
M2C_UNK func_00252B8C(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK *); /* extern */
s32 func_00252C18(M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK)); /* extern */
M2C_UNK (***func_00252E1C())(M2C_UNK, s8 *, M2C_UNK); /* extern */
M2C_UNK func_00253E1C();                      /* extern */
M2C_UNK func_00253F20();                      /* extern */
s32 func_002544B4();                       /* extern */
s32 func_0025C8D0();                 /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                        /* extern */
s32 func_0025F26C();                        /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_0026CAE0();                            /* extern */
M2C_UNK func_0026CB18();                            /* extern */
M2C_UNK func_0026CBC4();                            /* extern */
M2C_UNK func_0026CC30();                            /* extern */
M2C_UNK func_0026CC74();                     /* extern */
M2C_UNK func_0026CCC0();                            /* extern */
M2C_UNK func_0026CD6C();                         /* extern */
M2C_UNK func_0026DD4C();                 /* extern */
M2C_UNK func_0026DDC8();                      /* extern */
M2C_UNK func_0026DF50();                      /* extern */
M2C_UNK func_0026DF68();                      /* extern */
s32 *func_00270144();                     /* extern */
s64 func_002716BC();                                /* extern */
M2C_UNK func_0027651C();                /* extern */
M2C_UNK func_002767F4();                         /* extern */
s32 func_00276B68(); /* extern */
M2C_UNK func_00277138();         /* extern */
M2C_UNK func_002773D4();       /* extern */
M2C_UNK func_00278014();                         /* extern */
M2C_UNK func_002782E0();                         /* extern */
s32 func_00281870();                                /* extern */
void *func_00281994();                           /* extern */
M2C_UNK func_002819FC();                         /* extern */
void *func_00284224();                              /* extern */
M2C_UNK func_0028469C();       /* extern */
M2C_UNK func_0028572C();       /* extern */
M2C_UNK func_00285774(); /* extern */
M2C_UNK func_002857AC(); /* extern */
M2C_UNK func_002874B4();                         /* extern */
M2C_UNK func_00288498();   /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_00288798();                            /* extern */
M2C_UNK func_00288BD4();    /* extern */
M2C_UNK func_0028FA34();   /* extern */
void *func_00290E3C();                           /* extern */
M2C_UNK func_00291180();                            /* extern */
M2C_UNK func_002911F0();                      /* extern */
M2C_UNK func_00291218();                            /* extern */
M2C_UNK func_0029128C();                      /* extern */
s32 func_00291E68();                          /* extern */
M2C_UNK func_00291EC8();                /* extern */
s32 func_00291F2C();  /* extern */
M2C_UNK func_002966C0();          /* extern */
M2C_UNK func_00297710();  /* extern */
M2C_UNK func_002980EC();                  /* extern */
M2C_UNK func_00299A68();                  /* extern */
M2C_UNK func_0029ACDC();                /* extern */
M2C_UNK func_0029B0C8();                            /* extern */
M2C_UNK func_0029B0F4();                       /* extern */
M2C_UNK func_0029B83C();                         /* extern */
void *func_0029B8F8();                         /* extern */
s32 func_0029BA28();                          /* extern */
M2C_UNK func_0029BCF8(); /* extern */
M2C_UNK func_002A7B3C();                         /* extern */
M2C_UNK func_002A8238();      /* extern */
M2C_UNK func_002A824C();               /* extern */
M2C_UNK func_002A8264();                         /* extern */
M2C_UNK func_002A8930();              /* extern */
s8 **func_002A8F60();                 /* extern */
s8 **func_002A8FFC();                   /* extern */
M2C_UNK func_002A9084();             /* extern */
void *func_002A91D8();                  /* extern */
M2C_UNK func_002A9FDC();                /* extern */
M2C_UNK func_002AB7B4();                         /* extern */
M2C_UNK func_002ABCA0();               /* extern */
M2C_UNK func_002AC3B0();                         /* extern */
M2C_UNK func_002AC5E0();                         /* extern */
M2C_UNK func_002AD2E0();                      /* extern */
M2C_UNK func_002ADBE0();                      /* extern */
f32 func_002AE990();                          /* extern */
M2C_UNK func_002AEC88();                         /* extern */
M2C_UNK func_002AEE28();                         /* extern */
M2C_UNK func_002AF478();                         /* extern */
M2C_UNK func_002AF860();                         /* extern */
M2C_UNK func_002AFF08();                         /* extern */
M2C_UNK func_002AFF64();                         /* extern */
M2C_UNK func_002B0840();                         /* extern */
M2C_UNK func_002B0914();                         /* extern */
M2C_UNK func_002B1258();                      /* extern */
M2C_UNK func_002B14AC();                      /* extern */
M2C_UNK func_002B19D4();                         /* extern */
M2C_UNK func_002B1AB0();                         /* extern */
M2C_UNK func_002B20C0();                         /* extern */
M2C_UNK func_002B2348();                         /* extern */
M2C_UNK func_002B2B30();                         /* extern */
M2C_UNK func_002B2C18();                         /* extern */
M2C_UNK func_002B2FE8();                         /* extern */
M2C_UNK func_002B301C();                         /* extern */
M2C_UNK func_002B3354();                         /* extern */
M2C_UNK func_002B33AC();                         /* extern */
M2C_UNK func_002B3630();                      /* extern */
M2C_UNK func_002B3924();                      /* extern */
M2C_UNK func_002B392C();                      /* extern */
M2C_UNK func_002B3F04();                         /* extern */
M2C_UNK func_002B3F0C();                         /* extern */
M2C_UNK func_002B43A0(void *, M2C_UNK (***)(M2C_UNK, s8 *, M2C_UNK), M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_002B4490();                      /* extern */
M2C_UNK func_002B44C4();           /* extern */
M2C_UNK func_002B450C();           /* extern */
M2C_UNK func_002B46E4();           /* extern */
M2C_UNK func_002B472C();                 /* extern */
M2C_UNK func_002B4778();           /* extern */
M2C_UNK func_002B4904();      /* extern */
M2C_UNK func_002B4DE0(); /* extern */
M2C_UNK func_002B4EC4(); /* extern */
M2C_UNK func_002B508C();  /* extern */
M2C_UNK func_002B574C();           /* extern */
M2C_UNK func_002B5774(); /* extern */
M2C_UNK func_002B592C();                 /* extern */
M2C_UNK func_002B5AB0();                      /* extern */
M2C_UNK func_002B6D68();                         /* extern */
M2C_UNK func_002B707C();                         /* extern */
M2C_UNK func_002B8354();               /* extern */
void *func_003177D0();                           /* extern */
void **func_0032161C();                             /* extern */
s32 func_003216BC();                                /* extern */
void *func_00359E74();                 /* extern */
void *func_00359F44();                    /* extern */
M2C_UNK func_0035A1CC();    /* extern */
M2C_UNK func_0035AB88();                /* extern */
M2C_UNK func_00362178();          /* extern */
M2C_UNK func_003634D8();                            /* extern */
M2C_UNK func_003639AC();                            /* extern */
M2C_UNK func_0036C74C();                       /* extern */
s32 func_0036CC3C();                          /* extern */
M2C_UNK func_0036CC44();       /* extern */
M2C_UNK func_0036D610(); /* extern */
M2C_UNK *func_0036D6F4();             /* extern */
M2C_UNK func_0036D7C8(); /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
s32 func_0036EDAC();       /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_0036EDFC();                   /* extern */
M2C_UNK func_0036F274();           /* extern */
s32 func_0036F508();     /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, s8 *, M2C_UNK); /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_00371388();                         /* extern */
M2C_UNK func_003713E0();                 /* extern */
M2C_UNK func_003713F8();                 /* extern */
M2C_UNK func_00371424(); /* extern */
M2C_UNK func_003714A0();         /* extern */
M2C_UNK func_0037A6DC();                 /* extern */
f32 func_0037A6E4();                          /* extern */
M2C_UNK func_0037A6FC();                 /* extern */
M2C_UNK func_0037A738();                 /* extern */
M2C_UNK func_003885BC();                         /* extern */
M2C_UNK func_00388780();                       /* extern */
s32 func_00388858();                           /* extern */
s32 func_0038A57C();                          /* extern */
M2C_UNK func_0038A5E8();           /* extern */
M2C_UNK func_0038A854();                /* extern */
s32 func_0038AA78();              /* extern */
M2C_UNK func_0038C3E8();                      /* extern */
M2C_UNK func_0038C44C();          /* extern */
M2C_UNK func_0038C638();                      /* extern */
M2C_UNK func_0038C6B4();                      /* extern */
M2C_UNK func_0038CFD0();                         /* extern */
M2C_UNK func_0038CFD8();                         /* extern */
M2C_UNK func_0038D280();                      /* extern */
M2C_UNK func_0038D2DC();                 /* extern */
M2C_UNK func_0038D610();             /* extern */
M2C_UNK func_0038D9CC();             /* extern */
M2C_UNK func_0038DA38();     /* extern */
M2C_UNK func_0038DA5C();             /* extern */
M2C_UNK func_0038DAC8();     /* extern */
M2C_UNK func_0038DBF8();        /* extern */
M2C_UNK func_0038DF98(); /* extern */
M2C_UNK func_0038E094();              /* extern */
s128 *func_0038E4BC();               /* extern */
M2C_UNK func_0038EBB8();            /* extern */
M2C_UNK func_0038EC34();    /* extern */
M2C_UNK func_0038EFC8();                 /* extern */
M2C_UNK func_0038F028();         /* extern */
M2C_UNK func_0038F560();                 /* extern */
M2C_UNK func_0038F8EC(); /* extern */
M2C_UNK func_0038F998();       /* extern */
s32 func_0038FCC4(); /* extern */
M2C_UNK func_0041A3B0();                       /* extern */
M2C_UNK func_0041A3D8(); /* extern */
s128 *func_0041B800();                       /* extern */
s128 func_0041B8B0();                            /* extern */
s32 func_0041D2F8();                             /* extern */
s32 func_0041D548();                             /* extern */
f32 func_0041D640();                        /* extern */
s32 func_00423E88();                        /* extern */
M2C_UNK func_00428B80();                   /* extern */
f32 func_00428C18();                          /* extern */
s32 func_00428C48();                     /* extern */
M2C_UNK func_00441F40();                        /* extern */
M2C_UNK func_00441F70();            /* extern */
M2C_UNK func_004432CC();                      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
s128 func_0044BD80();             /* extern */
s32 func_0044BDD8();                /* extern */
s32 func_0044BE58();                  /* extern */
f32 func_0044C39C();                         /* extern */
f32 func_0044C3A8();                         /* extern */
f32 func_0044C3B8();                         /* extern */
M2C_UNK func_0044C3C8();                /* extern */
M2C_UNK func_0044C3DC();            /* extern */
void *func_0044E280();                           /* extern */
M2C_UNK func_004748AC();            /* extern */
s32 func_00498A38();                         /* extern */
s32 func_004F05E8();                         /* extern */
M2C_UNK func_0051E6F0();                 /* extern */
s32 func_0051EF34();                                /* extern */
M2C_UNK func_0051EF7C();      /* extern */
M2C_UNK func_00522398(); /* extern */
M2C_UNK func_00523008();                      /* extern */
M2C_UNK func_0052301C();                   /* extern */
M2C_UNK func_00523850();         /* extern */
M2C_UNK func_005238D0();  /* extern */
M2C_UNK func_005241CC();                       /* extern */
M2C_UNK func_005242F4();              /* extern */
M2C_UNK func_00524504();            /* extern */
M2C_UNK func_00524544();                       /* extern */
M2C_UNK func_005252B0();           /* extern */
M2C_UNK func_00525304();           /* extern */
s32 func_005254DC();                         /* extern */
s32 func_0052555C();                         /* extern */
s32 func_005255DC();                         /* extern */
s128 *func_0052565C();                       /* extern */
s32 func_005256DC();                         /* extern */
s32 func_0052575C();                         /* extern */
s32 func_005257DC();                         /* extern */
s32 func_0052585C();                         /* extern */
M2C_UNK func_005264FC();                         /* extern */
M2C_UNK func_0052C494();                      /* extern */
M2C_UNK func_0052C728();                       /* extern */
M2C_UNK func_005310D8();             /* extern */
M2C_UNK func_00626C68();                        /* extern */
M2C_UNK func_00626C70();                        /* extern */
M2C_UNK func_00626D48();                  /* extern */
M2C_UNK func_00626FB0();                 /* extern */
M2C_UNK func_00627128();            /* extern */
M2C_UNK func_006271F8();                        /* extern */
M2C_UNK func_00627600();            /* extern */
s32 func_00627C68();        /* extern */
s32 func_00627E60();                       /* extern */
void *malloc(s32);                                  /* extern */
M2C_UNK sceCdReadClock(M2C_UNK *, s32);             /* extern */
M2C_UNK sceGsSyncPath(M2C_UNK, M2C_UNK);            /* extern */
s32 sceGsSyncV(M2C_UNK);                            /* extern */
M2C_UNK sprintf(s128 **, M2C_UNK *, s32, u8, M2C_UNK *); /* extern */
s32 strcmp(s32, s128 *);                            /* extern */
M2C_UNK strcpy(s32, s8 *);                          /* extern */
s32 strlen(s8 *);                                   /* extern */
M2C_UNK strncpy(void *, s32, M2C_UNK);              /* extern */
void *func_005229B8(); /* static */
s128 *func_00524214();           /* static */
void func_00524E64();                     /* static */
void func_00527B30(); /* static */
void func_00529FF4();          /* static */
void func_0052B048();                     /* static */
void func_0052C58C();                      /* static */
void func_0052F9DC();                     /* static */
extern s32 D_0063526C;
extern f32 D_00635488;
extern u8 D_006354F6;
extern u8 D_00635548;
extern u8 D_00647930;
extern void *D_00649434;
extern s32 D_0064943C;
extern M2C_UNK D_006496F8;
extern s32 D_00649910;
extern s32 D_00649DC4;
extern s32 D_00649DC8;
extern M2C_UNK D_00650B10;
extern M2C_UNK D_00650B18;
extern void *D_00691FE0;
extern f32 D_00691FEC;
extern s32 D_00691FF0;
extern s32 D_00691FF4;
extern s32 D_00691FF8;
extern s32 D_00691FFC;
extern s32 D_00692000;
extern void *D_00692004;
extern void *D_00692008;
extern M2C_UNK D_00692288;
extern M2C_UNK D_006923E8;
extern s128 *D_0069266C;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00699D38;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s128 *D_006A3320;
extern M2C_UNK D_006A4438;
extern M2C_UNK D_006A4B48;
extern M2C_UNK D_006AF7B8;
extern M2C_UNK D_006AF7F0;
extern M2C_UNK D_006AFAA0;
extern M2C_UNK D_006AFB78;
extern M2C_UNK D_006AFBB0;
extern M2C_UNK D_006AFBC0;
extern M2C_UNK D_006AFBE8;
extern M2C_UNK D_006AFC38;
extern M2C_UNK D_006AFC58;
extern s128 **D_006AFC78;
extern M2C_UNK D_006AFC98;
extern s128 **D_006AFCB8;
extern s128 **D_006AFCD8;
extern M2C_UNK D_006AFCF8;
extern M2C_UNK D_006AFD18;
extern M2C_UNK D_006AFD38;
extern M2C_UNK D_006AFD58;
extern M2C_UNK D_006AFD78;
extern M2C_UNK D_006AFDB8;
extern M2C_UNK D_006AFDF8;
extern M2C_UNK D_006AFE38;
extern M2C_UNK D_006AFF38;
extern M2C_UNK D_006B0008;
extern M2C_UNK D_006B00C8;
extern M2C_UNK D_006B00E0;
extern M2C_UNK D_006B0160;
extern M2C_UNK D_006B0178;
extern s8 D_006EE128;
extern f32 D_006EE138;
extern M2C_UNK D_006EE158;
extern M2C_UNK D_006EE160;
extern M2C_UNK D_006EE168;
extern M2C_UNK D_006EE170;
extern f32 D_006EE194;
extern f32 D_006EE198;
extern f32 D_006EE218;
extern f32 D_006EE21C;
extern f32 D_006EE57C;
extern f32 D_006EE580;
extern f32 D_006EE584;
extern f32 D_006EE588;
extern f32 D_006EE58C;
extern f32 D_006EE590;
extern f32 D_006EE594;
extern f32 D_006EE598;
extern f32 D_006EE59C;
extern f32 D_006EE5A0;
extern M2C_UNK D_006EE7E8;
extern f32 D_006EF47C;
extern M2C_UNK D_006EF6F8;
extern s128 D_006EF738;
extern s128 D_006EF748;
extern M2C_UNK D_006EF758;
extern M2C_UNK D_006EF768;
extern s128 D_006EF778;
extern s128 D_006EF7C8;
extern s128 D_006EF7D8;
extern s128 D_006EF7E0;
extern s128 D_006EF7E8;
extern M2C_UNK D_006EF810;
extern M2C_UNK D_006EF830;
extern s8 D_006EF848;
extern s8 D_006EF850;
extern s8 D_006EF858;
extern f32 D_006EF864;
extern f32 D_006EF868;
extern f32 D_006EF86C;
extern f32 D_006EF870;
extern f32 D_006EF874;
extern f32 D_006EF878;
extern f32 D_006EF87C;
extern f32 D_006EF880;
extern f32 D_006EF884;
extern f32 D_006EF888;
extern f32 D_006EF88C;
extern s8 D_006EF8D0;
extern s8 D_006EF8D8;
extern M2C_UNK D_006EF958;
extern s128 D_006EF990;
extern s128 D_006EF9A0;
extern s128 D_006EF9B0;
extern M2C_UNK D_006EF9C0;
extern M2C_UNK D_006EF9E0;
extern M2C_UNK D_006EFA00;
extern M2C_UNK D_006EFA20;
extern M2C_UNK D_006EFA40;
extern M2C_UNK D_006EFA60;
extern f32 D_006EFA70;
extern s128 D_006EFA80;
extern M2C_UNK D_006EFA90;
extern f32 D_006EFAB0;
extern f32 D_006EFAB4;
extern f32 D_006EFAB8;
extern f32 D_006EFABC;
extern M2C_UNK D_006EFAD0;
extern s128 D_006EFAF0;
extern s128 D_006EFB20;
extern M2C_UNK D_006EFDA0;
extern M2C_UNK D_006EFDC0;
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, s8 *, M2C_UNK);
extern M2C_UNK D_006EFDE8;
extern M2C_UNK D_006EFDF8;
extern M2C_UNK D_006EFE10;
extern M2C_UNK D_006EFE28;
extern M2C_UNK D_006EFE38;
extern f32 D_006EFE40;
extern f32 D_006EFE44;
extern f32 D_006EFE48;
extern f32 D_006EFE4C;
extern s128 D_006EFE50;
extern s128 D_006EFE60;
extern M2C_UNK D_006EFE70;
extern f32 D_006EFE84;
extern f32 D_006EFE88;
extern f32 D_006EFE8C;
extern M2C_UNK D_006EFF80;
extern M2C_UNK D_006EFF90;
extern M2C_UNK D_006F0060;
extern f32 D_006F006C;
extern f32 D_006F0070;
extern f32 D_006F0090;
extern M2C_UNK D_006F0208;
extern M2C_UNK D_006F0218;
extern f32 D_006F0224;
extern f32 D_006F0228;
extern f32 D_006F022C;
extern f32 D_006F0230;
extern f32 D_006F0234;
extern f32 D_006F0238;
extern f32 D_006F023C;
extern f32 D_006F0240;
extern f32 D_006F0244;
extern f32 D_006F0248;
extern f32 D_006F024C;
extern f32 D_006F0250;
extern f32 D_006F0254;
extern f32 D_006F0258;
extern f32 D_006F025C;
extern f32 D_006F0260;
extern f32 D_006F0264;
extern f32 D_006F0268;
extern f32 D_006F026C;
extern f32 D_006F0270;
extern f32 D_006F0274;
extern f32 D_006F0278;
extern f32 D_006F027C;
extern f32 D_006F0280;
extern f32 D_006F0284;
extern f32 D_006F0288;
extern f32 D_006F028C;
extern f32 D_006F0290;
extern f32 D_006F0294;
extern f32 D_006F0298;
extern f32 D_006F029C;
extern f32 D_006F02A0;
extern f32 D_006F02A4;
extern f32 D_006F02A8;
extern f32 D_006F02AC;
extern f32 D_006F02B0;
extern f32 D_006F02B4;
extern f32 D_006F02B8;
extern f32 D_006F02BC;
extern f32 D_006F02C0;
extern f32 D_006F02C4;
extern f32 D_006F02C8;
extern f32 D_006F02CC;
extern f32 D_006F02D0;
extern f32 D_006F02D4;
extern f32 D_006F02D8;
extern f32 D_006F02DC;
extern f32 D_006F02E0;
extern f32 D_006F02E4;
extern f32 D_006F02E8;
extern f32 D_006F02EC;
extern f32 D_006F02F0;
extern f32 D_006F02F4;
extern f32 D_006F02F8;
extern f32 D_006F02FC;
extern f32 D_006F0300;
extern f32 D_006F0304;
extern f32 D_006F0308;
extern f32 D_006F030C;
extern f32 D_006F0310;
extern f32 D_006F0314;
extern f32 D_006F0318;
extern M2C_UNK D_006F0358;
extern f32 D_006F0360;
extern f32 D_006F0364;
extern f32 D_006F0368;
extern f32 D_006F036C;
extern f32 D_006F0370;
extern f32 D_006F0374;
extern f32 D_006F0378;
extern f32 D_006F037C;
extern f32 D_006F0380;
extern f32 D_006F0384;
extern f32 D_006F0388;
extern f32 D_006F038C;
extern f32 D_006F0390;
extern f32 D_006F0394;
extern f32 D_006F0398;
extern f32 D_006F039C;
extern f32 D_006F03A0;
extern f32 D_006F03A4;
extern f32 D_006F03A8;
extern f32 D_006F03AC;
extern f32 D_006F03B0;
extern f32 D_006F03B4;
extern f32 D_006F03B8;
extern f32 D_006F03BC;
extern f32 D_006F03C0;
extern f32 D_006F03C4;
extern f32 D_006F03C8;
extern f32 D_006F03CC;
extern f32 D_006F03D0;
extern f32 D_006F03D4;
extern f32 D_006F03D8;
extern s8 D_006F0A70;
extern s8 D_006F0A88;
extern M2C_UNK D_006F0D90;
extern s8 D_006F0DB8;
extern s8 D_006F0DC8;
extern M2C_UNK D_006F1078;
extern s8 D_006F11C0;
extern s8 D_006F1250;
extern s8 D_006F12B8;
extern s8 D_006F12F8;
extern s8 D_006F1310;
extern s8 D_006F1320;
extern M2C_UNK D_006F1330;
extern f32 D_006F1338;
extern M2C_UNK D_006F1340;
extern M2C_UNK D_006F1360;
extern M2C_UNK D_006F1380;
extern s8 D_006F13A0;
extern s8 D_006F13B0;
extern M2C_UNK D_006F13C0;
extern M2C_UNK D_006F13E0;
extern s8 D_006F1580;
extern f32 D_006F15C4;
extern f32 D_006F15DC;
extern f32 D_006F15F8;
extern f32 D_006F15FC;
extern s8 D_006F1600;
extern s8 D_006F1618;
extern s8 D_006F1630;
extern s8 D_006F1648;
extern s8 D_006F1660;
extern s8 D_006F1678;
extern s8 D_006F1690;
extern s8 D_006F16A8;
extern s8 D_006F16C0;
extern s8 D_006F16D8;
extern s8 D_006F16F0;
extern s8 D_006F17A0;
extern f32 D_006F17B4;
extern f32 D_006F17B8;
extern s8 D_006F19B0;
extern M2C_UNK D_006F19E0;
extern M2C_UNK D_006F1A10;
extern M2C_UNK D_006F1A30;
extern f32 D_006F1A48;
extern f32 D_006F1A4C;
extern M2C_UNK D_006F1CF0;
extern M2C_UNK D_006F1DB0;
extern M2C_UNK D_006F1DB8;
extern M2C_UNK D_006F1E90;
extern M2C_UNK D_006F1F10;
extern M2C_UNK D_006F1FD0;
extern M2C_UNK D_006F1FD8;
extern M2C_UNK D_006F2010;
extern M2C_UNK D_006F2030;
extern M2C_UNK D_006F2050;
extern M2C_UNK D_006F2070;
extern M2C_UNK D_006F2090;
extern M2C_UNK D_006F20B0;
extern M2C_UNK D_006F20D0;
extern M2C_UNK D_006F20E0;
extern M2C_UNK D_006F20E8;
extern M2C_UNK D_006F20F8;
extern M2C_UNK D_006F2108;
extern M2C_UNK D_006F2118;
extern M2C_UNK D_006F2128;
extern M2C_UNK D_006F2138;
extern M2C_UNK D_006F2140;
extern M2C_UNK D_006F2150;
extern M2C_UNK D_006F2160;
extern M2C_UNK D_006F2170;
extern f32 D_006F2178;
extern f32 D_006F217C;
extern M2C_UNK D_006F2180;
extern M2C_UNK D_006F21A0;
extern M2C_UNK D_006F21B0;
extern M2C_UNK D_006F21B8;
extern M2C_UNK D_006F21C0;
extern f32 D_006F21C8;
extern f32 D_006F21CC;
extern f32 D_006F21D0;
extern f32 D_006F21D4;
extern f32 D_006F21D8;
extern f32 D_006F21DC;
extern f32 D_006F21E0;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s64 D_0072D490;
extern s32 D_0072D498;
extern s64 D_0072D4A0;
extern s8 D_0072D4B8;
extern f32 D_0072D4C0;
extern f32 D_0072D4C4;
extern M2C_UNK D_0073FD10;
extern s128 D_0073FD30;
extern s128 D_0073FD40;
extern s128 D_0073FD50;
extern M2C_UNK D_00772748;
extern s128 *D_00772760;
extern M2C_UNK func_00291148;
/*
Decompilation failure in function func_0051D144:
Cannot find branch target .L0051D130
*/
/*
Decompilation failure in function func_005212E0:
Found jr instruction at _chunk.s line 2585, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00522BD8:
Cannot find branch target .L00522BC4
*/
/*
Decompilation failure in function func_00527054:
Found jr instruction at _chunk.s line 6279, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00528290:
Found jr instruction at _chunk.s line 7447, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0052E5B0:
Found jr instruction at _chunk.s line 12910, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0052FB10:
Found jr instruction at _chunk.s line 14505, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_005302A4:
Found jr instruction at _chunk.s line 14949, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0052A978(void *arg0, void *arg1) {
    s128 temp_t7;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg1;
    func_0052B048();
    M2C_FIELD(var_s0, s32 *, 0x140) = 0;
    M2C_FIELD(var_s0, s128 *, 0x1B0) = (s128) M2C_FIELD(var_s1, s128 *, 0);
    M2C_FIELD(var_s0, s32 *, 0x1F0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1F8) = 0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B0008;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s128 *, 0x1C0) = (s128) M2C_FIELD(var_s1, s128 *, 0x10);
    temp_t7 = 0;
    M2C_FIELD(var_s0, s128 *, 0x1E0) = temp_t7;
    M2C_FIELD(var_s0, s128 *, 0x1D0) = temp_t7;
}
