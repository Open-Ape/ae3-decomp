#include "common.h"
#include "m2c_macros.h"

s64 GetTimerSystemTime();                           /* extern */
s64 __divdi3(s64, M2C_UNK);                         /* extern */
s32 __umoddi3(s64, s32);                            /* extern */
f32 dptofp(s32);                                    /* extern */
M2C_UNK func_001032FC(M2C_UNK, M2C_UNK *, M2C_UNK *, s32); /* extern */
M2C_UNK func_00103310(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK func_0015C07C(s32, M2C_UNK **);             /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
s32 func_0015C1E8(M2C_UNK *);                       /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK **);       /* extern */
M2C_UNK func_001E45A0(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E4A64(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E4BC4(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E71C0(s32);                         /* extern */
M2C_UNK func_001E744C(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7464(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7470(s32);                         /* extern */
M2C_UNK func_001E7614(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_001E8380(M2C_UNK *);                   /* extern */
s32 func_001E8BE8(M2C_UNK *, M2C_UNK *, s128 *);    /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_00202DE8(M2C_UNK, f32);                /* extern */
s32 func_00207F84();                                /* extern */
M2C_UNK func_0020AF68(void *);                      /* extern */
M2C_UNK func_0020B944(s32);                         /* extern */
s32 func_0020BAE8(s128 *);                          /* extern */
M2C_UNK func_0020BD78(s32, M2C_UNK, f32);           /* extern */
s32 func_00221644();                                /* extern */
M2C_UNK func_0023C3D8(s32, s128 *);                 /* extern */
M2C_UNK func_0024025C(s32);                         /* extern */
M2C_UNK func_00240674();                            /* extern */
M2C_UNK func_00244348(s32, s32, M2C_UNK, M2C_UNK);  /* extern */
s8 func_002445E4(s32, s32, M2C_UNK);                /* extern */
s8 func_0024462C(s32, s32);                         /* extern */
s8 func_00244650(s32, s32);                         /* extern */
s8 func_00244674(s32, M2C_UNK, M2C_UNK, void *, s32, s32, s32); /* extern */
M2C_UNK func_002446E4(s32, void *, s32);            /* extern */
M2C_UNK func_00244708(s32, void *);                 /* extern */
M2C_UNK func_0024B820(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DC84(M2C_UNK *, M2C_UNK *);            /* extern */
s32 func_0024DC9C(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00252B3C(s32, M2C_UNK *, s32, M2C_UNK);    /* extern */
M2C_UNK func_00252B8C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00252C18(s32);                             /* extern */
s32 func_00252C70(s32, M2C_UNK *, s32, M2C_UNK);    /* extern */
M2C_UNK func_00252CA4(s32, s32, s32);               /* extern */
M2C_UNK func_00252CBC(s32, s32, s32);               /* extern */
void *func_00252CD8(s32, s32, s32);                   /* extern */
M2C_UNK func_00252CF0(s32, M2C_UNK);                /* extern */
void *func_00252D10(s32, s32);                      /* extern */
M2C_UNK func_00252D28(s32, s32, s32, M2C_UNK);      /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_00253E1C(M2C_UNK *);                   /* extern */
M2C_UNK func_00253F20(M2C_UNK *);                   /* extern */
M2C_UNK func_00253FBC(M2C_UNK *, M2C_UNK, s32);     /* extern */
M2C_UNK func_00254094(M2C_UNK *, f32);              /* extern */
s128 *func_002540CC(M2C_UNK *);                     /* extern */
M2C_UNK func_002540E4(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00254560(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_00256CD0(s32);                         /* extern */
M2C_UNK func_00256D2C(void *);                      /* extern */
M2C_UNK func_00256DA4(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00257C78(void *);                      /* extern */
M2C_UNK func_00257D1C(void *);                      /* extern */
M2C_UNK func_002580AC(void *);                      /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0(void *);                      /* extern */
M2C_UNK func_00267F8C(s32, s128 *);                 /* extern */
M2C_UNK func_0026831C(void *, s32, M2C_UNK, f32);   /* extern */
s32 func_0026A854(void *);                          /* extern */
s128 func_0026A8F4(s32, s128);                      /* extern */
M2C_UNK func_0026AEEC(void *, M2C_UNK, f32);        /* extern */
s32 func_0026AFAC(void *);                          /* extern */
M2C_UNK func_0026B660(void *);                      /* extern */
M2C_UNK func_0026C9A0(s32, s32, s128);              /* extern */
s32 func_0026C9B8(s32, void *, void *);             /* extern */
M2C_UNK func_0026C9D4(s32);                         /* extern */
M2C_UNK func_0026D030(M2C_UNK *);                   /* extern */
M2C_UNK func_0026D0D0(M2C_UNK *);                   /* extern */
M2C_UNK func_0026DD4C(void *, s32);                 /* extern */
M2C_UNK func_0026DDC8(void *);                      /* extern */
M2C_UNK func_0026DF68(void *);                      /* extern */
M2C_UNK func_0026E704(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026E7D8(M2C_UNK *);                   /* extern */
s32 func_0026E8D4(M2C_UNK *, M2C_UNK);              /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0027242C(s32, void *, M2C_UNK *, s128, s32); /* extern */
M2C_UNK func_002725A8();                            /* extern */
M2C_UNK func_0027996C(s32);                         /* extern */
M2C_UNK func_0027C4E0(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0027CE10(s32);                         /* extern */
M2C_UNK func_0027E710(s128 *, s32, s32, s32);       /* extern */
M2C_UNK func_0027EEBC(s32, s128 *);                 /* extern */
M2C_UNK func_0027F7FC(s32, M2C_UNK);                /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, M2C_UNK);  /* extern */
M2C_UNK func_00280310(void *, M2C_UNK *, s128, s32); /* extern */
M2C_UNK func_00280328(void *, s32, M2C_UNK *);      /* extern */
M2C_UNK func_00280364(void *, s32);                 /* extern */
M2C_UNK func_00280544(void *, s32);                 /* extern */
M2C_UNK func_002805B8(void *);                      /* extern */
M2C_UNK func_00281470(void *, s32);                 /* extern */
s32 func_00281870();                                /* extern */
s32 func_002818B8(s32, s128 *);                     /* extern */
s32 func_00281994(s32);                             /* extern */
s32 func_002819EC(s32);                             /* extern */
s32 func_00283F54(s32);                             /* extern */
M2C_UNK func_00284140(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0028419C();                            /* extern */
M2C_UNK func_00284230(void *, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_00284570(s32, s32, s32);               /* extern */
s64 func_002845A0();                                /* extern */
s32 func_002845DC(s32);                             /* extern */
void **func_002845F8(s32);                          /* extern */
M2C_UNK func_00284614(s32);                         /* extern */
void *func_00285D80();                              /* extern */
void *func_00285E0C();                              /* extern */
M2C_UNK func_00287EA8(void *, s128 *, void *);      /* extern */
s32 func_0028843C();                                /* extern */
M2C_UNK func_00288530(s32);                         /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A3D0(s32, M2C_UNK *, s32, M2C_UNK); /* extern */
M2C_UNK func_0028A820(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_0028F148(s128 *, s32, s32, f32, f32);  /* extern */
M2C_UNK func_0028F1E0(M2C_UNK *);                   /* extern */
M2C_UNK func_0028F1E8(s32, f32);                    /* extern */
s32 func_0028F1F8(M2C_UNK *);                       /* extern */
s32 func_00292F1C(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_002932A0(void *);                      /* extern */
M2C_UNK func_00293330(void *, s32, s32);            /* extern */
M2C_UNK func_002944F0(void *);                      /* extern */
M2C_UNK func_00294698(void *, M2C_UNK);             /* extern */
s32 func_0029C084();                                /* extern */
M2C_UNK func_002A2438(s128 *);                      /* extern */
M2C_UNK func_002A2FD8(void *);                      /* extern */
M2C_UNK func_002A3B4C(s128 *);                      /* extern */
s32 func_002A3C4C(s128 *);                          /* extern */
M2C_UNK func_002A4004(s128 *);                      /* extern */
M2C_UNK func_002A40E0(s128 *);                      /* extern */
M2C_UNK func_002A448C(s128 *);                      /* extern */
M2C_UNK func_002A4760(s128 *);                      /* extern */
M2C_UNK func_002A51E4(s128 *);                      /* extern */
M2C_UNK func_002A5CD0(s128 *);                      /* extern */
M2C_UNK func_002A73B4(s128 *);                      /* extern */
M2C_UNK func_002A7AF8(M2C_UNK *);                   /* extern */
M2C_UNK func_002A7F08(M2C_UNK *);                   /* extern */
M2C_UNK func_002A81D4(s32, M2C_UNK);                /* extern */
M2C_UNK func_002A8724(s32, void *);                 /* extern */
M2C_UNK func_002A8870(M2C_UNK *);                   /* extern */
M2C_UNK func_002A8930(void *, u8);                  /* extern */
M2C_UNK func_002A89E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_002A8D84(M2C_UNK *);                   /* extern */
void *func_002A8F60(void *, s128 *);                /* extern */
void *func_002A8FFC(void *, M2C_UNK *);             /* extern */
void *func_002A91D8(void *, M2C_UNK *);             /* extern */
M2C_UNK func_002ABCA0(s32, f32, f32);               /* extern */
M2C_UNK func_002ABE84(s32, s32, f32);               /* extern */
M2C_UNK func_002B20B8(s32, s32, f32);               /* extern */
M2C_UNK func_002B8354(s32, f32, f32);               /* extern */
M2C_UNK func_002D99EC();                            /* extern */
void *func_00359E74(s128 *, s128);                  /* extern */
void *func_00359EF8(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s128 *func_00359F44(s128 *, s128 *);                /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00362178(s128 *, s128, s128);          /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0036C1F8(void *);                      /* extern */
M2C_UNK func_0036C308(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0036C3B4(void *, s32, s32, M2C_UNK);   /* extern */
M2C_UNK func_0036D5A8(void *);                      /* extern */
s32 func_0036D6F4(void *, s32);                     /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32, s8);                         /* extern */
M2C_UNK func_003714A0(s128 *, s32, s128 *, s128, s128); /* extern */
M2C_UNK func_003714F4(s32, s128 *, s128 *, s128, s128); /* extern */
s32 func_0038AA78(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_0038BE4C(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0038BE60(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0038C16C(s128 *);                      /* extern */
M2C_UNK func_0038C1A0(s128 *, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0038C444(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0038C44C(s128 *, f32, f32, f32);       /* extern */
M2C_UNK func_0038C618(s128 *, f32, f32);            /* extern */
M2C_UNK func_0038C638(s128 *);                      /* extern */
M2C_UNK func_0038D280(s128 *);                      /* extern */
M2C_UNK func_0038D2DC(s128 *, s32);                 /* extern */
M2C_UNK func_0038D4FC(M2C_UNK *);                   /* extern */
M2C_UNK func_0038D610(s128 *, s32);                 /* extern */
M2C_UNK func_0038D9CC(void **, M2C_UNK);            /* extern */
M2C_UNK func_0038DA38(s128 *, s32, M2C_UNK);        /* extern */
M2C_UNK func_0038DA5C(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0038DAC8(s128 *, s32, M2C_UNK);        /* extern */
M2C_UNK func_0038DBF8(void **, M2C_UNK, f32);       /* extern */
M2C_UNK func_0038DE20(s128 *, s32);                 /* extern */
M2C_UNK func_0038DEB0(s128 *, s32, M2C_UNK, f32, f32, f32); /* extern */
M2C_UNK func_0038E0F4(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0038E2E8(s128 *, M2C_UNK, f32);        /* extern */
M2C_UNK func_0038E364(s128 *, s32);                 /* extern */
s32 func_0038E408(s128 *, M2C_UNK *);               /* extern */
s32 func_0038E4BC(s128 *, M2C_UNK *);               /* extern */
M2C_UNK func_0038EBB8(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0038F5D4(s128 *, s32, f32);            /* extern */
M2C_UNK func_0038F998(s32, M2C_UNK, f32, f32);      /* extern */
s32 func_0038FCC4(s128 *, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_003AE900(s32, s32);                        /* extern */
s32 func_003AF8F0(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_003AFC08(f32 *);                       /* extern */
void *func_003AFD98(void *, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
void *func_003AFDD8(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
void *func_003AFE58(void *, M2C_UNK, s32);          /* extern */
void *func_003B2448(int, int, int, int, int, int, int); /* extern */
s32 func_003B3B40(void *);                          /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
M2C_UNK func_003B76E8(s32, s32);                    /* extern */
M2C_UNK func_003B76F8(s32, s32);                    /* extern */
M2C_UNK func_003B7708(s32, s32);                    /* extern */
s32 func_003B7738(s32);                             /* extern */
u32 func_003B7740(s32, M2C_UNK);                  /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7820(s32);                             /* extern */
M2C_UNK func_003B7840(s32, s32);                    /* extern */
u32 func_003B7890(s32);                           /* extern */
M2C_UNK func_003B78B0(s32, void *);                 /* extern */
s32 func_003B7A00(s32, f32 *);                      /* extern */
s128 *func_003BAF48(s32);                           /* extern */
s128 *func_003BAF58(s32);                           /* extern */
void *func_003BAF68(s32);                           /* extern */
void *func_00403DA0();                              /* extern */
s32 *func_00412CB0(M2C_UNK);                        /* extern */
M2C_UNK func_00413280(s32 *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
s128 *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
s32 func_00428C30(M2C_UNK *);                       /* extern */
M2C_UNK func_00435A00();                            /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_00441F40(s128 *, s32, s128, s128, s128, s128, s128); /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
s128 func_0044BD80(s128, M2C_UNK, f32);             /* extern */
M2C_UNK *func_0044E420(M2C_UNK);                    /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_004C28E8(void *, M2C_UNK *);           /* extern */
s128 *func_004D259C();                              /* extern */
M2C_UNK *func_004FDD54(void *, M2C_UNK *, s32, s32); /* extern */
M2C_UNK func_0051B7FC(void *, s32, void *);         /* extern */
M2C_UNK func_0051C9B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0051CD50(s32, void *, void *);         /* extern */
M2C_UNK func_0051CDAC(void *);                      /* extern */
M2C_UNK func_0051DF88(s128 *, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_0051E8F4(s32, void *, void **);        /* extern */
M2C_UNK func_0051F0AC(void *, s128 **, void *);     /* extern */
M2C_UNK func_0051FBC8(s32);                         /* extern */
M2C_UNK func_0051FD98(s128 *, s32, s32, s32);       /* extern */
void *func_0051FF88(s32, M2C_UNK);                  /* extern */
M2C_UNK func_00520210(s32, void *, s32);            /* extern */
M2C_UNK func_005210E0(M2C_UNK *);                   /* extern */
s32 func_005212E0(s64, s32, s32);                   /* extern */
M2C_UNK func_00522434(void **, void *);             /* extern */
M2C_UNK func_00522694(void *, void *, f32 *);       /* extern */
s32 func_00522A34(s128 *, s32);                     /* extern */
M2C_UNK func_00522B3C(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00522B4C(M2C_UNK *);                   /* extern */
M2C_UNK func_00522BE8(s32, f32 *, f32 *);           /* extern */
M2C_UNK func_00522C48(void *);                      /* extern */
M2C_UNK func_00522C50(s128 *, void *);              /* extern */
M2C_UNK func_00523008(void *);                      /* extern */
M2C_UNK func_0052301C(void *);                      /* extern */
M2C_UNK func_0052322C(void *);                      /* extern */
s32 func_005255DC(M2C_UNK);                         /* extern */
M2C_UNK func_00528290(void ***, s32, f32);          /* extern */
M2C_UNK func_00528454(s32, f32);                    /* extern */
M2C_UNK func_0052967C(s32, f32);                    /* extern */
M2C_UNK func_0052A338(M2C_UNK);                     /* extern */
M2C_UNK func_0052A418(M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_0052A4E0(void *);                      /* extern */
M2C_UNK func_00536054(s128 *);                      /* extern */
M2C_UNK func_00536558(s128 *);                      /* extern */
M2C_UNK func_00537140(s128 *);                      /* extern */
M2C_UNK func_00537B48(s128 *);                      /* extern */
M2C_UNK func_00537E90(s128 *);                      /* extern */
M2C_UNK func_005383EC(s128 *);                      /* extern */
M2C_UNK func_0053894C(s128 *);                      /* extern */
M2C_UNK func_0053937C(s128 *);                      /* extern */
M2C_UNK func_0053CA28(s128 *, s32, s32, s32);       /* extern */
M2C_UNK func_0053D59C(M2C_UNK *);                   /* extern */
M2C_UNK memcpy(s32, void *, M2C_UNK);               /* extern */
M2C_UNK memmove(M2C_UNK **, void *, s32);           /* extern */
M2C_UNK sceDmaSend(s32 *, s32);                     /* extern */
M2C_UNK sceGsExecStoreImage(M2C_UNK *, s32);        /* extern */
M2C_UNK sceGsSetDefStoreImage(M2C_UNK *, s16, s16, M2C_UNK); /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, void *, s32); /* extern */
M2C_UNK strcat(M2C_UNK *, M2C_UNK *);               /* extern */
s32 strcmp(void *, M2C_UNK *);                      /* extern */
M2C_UNK strcpy(M2C_UNK *, M2C_UNK *);               /* extern */
s32 strlen(M2C_UNK *);                              /* extern */
void *func_00283FC8(void *);                        /* static */
s32 func_00284178();                                /* static */
s32 func_002845B0(void *arg0, void **arg1);         /* static */
void func_0028F2B8(s128 *arg0, void *arg1);         /* static */
void func_0029023C(void *arg0, s32 arg3, M2C_UNK, s32, f32); /* static */
void func_00291148();                               /* static */
M2C_UNK func_002A36FC(s128 *, M2C_UNK);             /* static */
s32 func_002A3EF4(s128 *arg0);                      /* static */
void func_002A41D0(s128 *arg0);                     /* static */
void func_002A7CF0(void *arg0);                     /* static */
void func_002A89A0(void *arg0, M2C_UNK *fparg0, f32); /* static */
void func_002A8B74(M2C_UNK *arg0);                  /* static */
extern M2C_UNK D_0029E6D4;
extern M2C_UNK D_002A0FEC;
extern M2C_UNK D_00628260;
extern u8 D_006354E0;
extern u8 D_006354E1;
extern u8 D_006354E4;
extern u8 D_006354E5;
extern u8 D_006354FD;
extern u8 D_00647930;
extern s32 D_0064942C;
extern void *D_00649434;
extern M2C_UNK *D_0064943C;
extern M2C_UNK D_006496F8;
extern s32 D_00649910;
extern s32 D_00649D60;
extern s128 *D_00649DC0;
extern s32 D_00649DC4;
extern s32 D_00649DC8;
extern s32 D_0064ADF0;
extern s32 D_0064AE00;
extern s32 D_0064AE10;
extern M2C_UNK D_0064AEA0;
extern f32 D_0064AEE0;
extern M2C_UNK D_00650BB0;
extern M2C_UNK D_00691FC0;
extern s128 *D_00691FC8;
extern s128 *D_00691FCC;
extern s32 D_00691FD4;
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern void *D_00691FE0;
extern s8 D_00691FE4;
extern M2C_UNK D_00692010;
extern s8 D_0069201C;
extern void ***D_00692020;
extern s32 D_00692024;
extern s32 D_00692028;
extern s128 **D_0069202C;
extern M2C_UNK D_00692030;
extern M2C_UNK D_006924E8;
extern s128 *D_006925A4;
extern s128 *D_006925A8;
extern s128 *D_006925AC;
extern s128 *D_006925B0;
extern s128 *D_006925B4;
extern M2C_UNK D_006925C8;
extern s128 *D_006925D4;
extern s128 *D_006925DC;
extern s128 *D_006925E0;
extern s128 *D_006925E4;
extern s128 *D_006925E8;
extern s128 *D_006925EC;
extern s128 *D_006925F0;
extern s128 *D_006925F4;
extern s128 *D_006925F8;
extern s128 *D_006925FC;
extern s128 *D_00692600;
extern s128 *D_00692604;
extern s128 *D_00692608;
extern s128 *D_0069260C;
extern M2C_UNK D_00692618;
extern M2C_UNK D_00692638;
extern M2C_UNK D_00699D38;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s128 *D_006A3320;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006AF8A0;
extern M2C_UNK D_006AF938;
extern M2C_UNK D_006AF960;
extern M2C_UNK D_006AF980;
extern M2C_UNK D_006AF9B0;
extern M2C_UNK D_006AF9F0;
extern M2C_UNK D_006AFA08;
extern M2C_UNK D_006AFA38;
extern M2C_UNK D_006AFA68;
extern M2C_UNK D_006AFB30;
extern M2C_UNK D_006AFB60;
extern M2C_UNK D_006AFED8;
extern M2C_UNK D_006AFEF0;
extern M2C_UNK D_006AFF08;
extern M2C_UNK D_006AFF68;
extern M2C_UNK D_006AFF98;
extern M2C_UNK D_006AFFB0;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006B0130;
extern M2C_UNK D_006B0198;
extern M2C_UNK D_006EDC50;
extern M2C_UNK D_006EDC60;
extern f32 D_006EDC70;
extern s64 D_006EDED8;
extern f32 D_006EDEE4;
extern f32 D_006EE524;
extern f32 D_006EE534;
extern f32 D_006EE5E0;
extern f32 D_006EE640;
extern f32 D_006EEEEC;
extern M2C_UNK D_006EF408;
extern M2C_UNK D_006EF410;
extern M2C_UNK D_006EF420;
extern M2C_UNK D_006EF428;
extern M2C_UNK D_006EF430;
extern M2C_UNK D_006EF440;
extern M2C_UNK D_006EF448;
extern M2C_UNK D_006EF4B8;
extern M2C_UNK D_006EF4C8;
extern M2C_UNK D_006EF4D0;
extern M2C_UNK D_006EF670;
extern M2C_UNK D_006EF678;
extern M2C_UNK D_006EF688;
extern f32 D_006EF924;
extern f32 D_006EFE90;
extern f32 D_006EFE94;
extern f32 D_006EFE98;
extern M2C_UNK D_006F0430;
extern M2C_UNK D_006F0A70;
extern f32 D_006F0A84;
extern M2C_UNK D_006F0A88;
extern M2C_UNK D_006F0AC0;
extern M2C_UNK D_006F0AD0;
extern M2C_UNK D_006F0AE8;
extern M2C_UNK D_006F0AF0;
extern M2C_UNK D_006F0B00;
extern M2C_UNK D_006F0B08;
extern M2C_UNK D_006F0B18;
extern M2C_UNK D_006F0B30;
extern M2C_UNK D_006F0B48;
extern M2C_UNK D_006F0B68;
extern f32 D_006F0B8C;
extern f32 D_006F0B90;
extern f32 D_006F0B94;
extern M2C_UNK D_006F0B98;
extern M2C_UNK D_006F0C00;
extern M2C_UNK D_006F0C10;
extern M2C_UNK D_006F0C70;
extern M2C_UNK D_006F0C98;
extern f32 D_006F0C9C;
extern f32 D_006F0CA0;
extern M2C_UNK D_006F0D90;
extern M2C_UNK D_006F0DC8;
extern M2C_UNK D_006F0DD0;
extern M2C_UNK D_006F0DE0;
extern f32 D_006F0E0C;
extern f32 D_006F0E10;
extern f32 D_006F0E14;
extern f32 D_006F0E18;
extern f32 D_006F0E1C;
extern f32 D_006F0E20;
extern M2C_UNK D_006F0EC8;
extern M2C_UNK D_006F0ED0;
extern M2C_UNK D_006F1170;
extern M2C_UNK D_006F1190;
extern f32 D_006F11A8;
extern f32 D_006F11AC;
extern f32 D_006F11DC;
extern M2C_UNK D_006F14C0;
extern M2C_UNK D_006F25A0;
extern M2C_UNK D_006F2600;
extern M2C_UNK D_006F2620;
extern M2C_UNK D_006F2F28;
extern M2C_UNK D_006F2F30;
extern M2C_UNK D_006F2F40;
extern M2C_UNK D_006F2F48;
extern M2C_UNK D_006F2F50;
extern M2C_UNK D_006F2F58;
extern M2C_UNK D_006F2F60;
extern M2C_UNK D_006F2F68;
extern M2C_UNK D_006F2F78;
extern M2C_UNK D_006F2F88;
extern M2C_UNK D_006F2F90;
extern f32 D_006F2F9C;
extern f32 D_006F2FA0;
extern M2C_UNK D_006F3250;
extern M2C_UNK D_006F3270;
extern M2C_UNK D_006F3290;
extern M2C_UNK D_006F3938;
extern M2C_UNK D_006F3940;
extern M2C_UNK D_006F3950;
extern M2C_UNK D_006F3960;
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
extern M2C_UNK D_006F4680;
extern M2C_UNK D_006F4690;
extern M2C_UNK D_006F46A0;
extern M2C_UNK D_006F46A8;
extern M2C_UNK D_006F46B0;
extern M2C_UNK D_006F46C0;
extern M2C_UNK D_006F46C8;
extern M2C_UNK D_006F46D8;
extern M2C_UNK D_006F46E0;
extern M2C_UNK D_006F46E8;
extern M2C_UNK D_006F46F8;
extern M2C_UNK D_006F4710;
extern M2C_UNK D_006F4718;
extern M2C_UNK D_006F4720;
extern M2C_UNK D_006F4728;
extern M2C_UNK D_006F4738;
extern M2C_UNK D_006F4748;
extern M2C_UNK D_006F4758;
extern M2C_UNK D_006F4768;
extern M2C_UNK D_006F4778;
extern M2C_UNK D_006F4788;
extern M2C_UNK D_006F4798;
extern M2C_UNK D_006F47A8;
extern M2C_UNK D_006F47B8;
extern M2C_UNK D_006F47C0;
extern M2C_UNK D_006F47C8;
extern M2C_UNK D_006F47D0;
extern M2C_UNK D_006F47D8;
extern M2C_UNK D_006F47E0;
extern M2C_UNK D_006F47E8;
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
extern M2C_UNK D_006F5050;
extern M2C_UNK D_006F5070;
extern M2C_UNK D_006F5090;
extern M2C_UNK D_006F50B0;
extern M2C_UNK D_006F5130;
extern M2C_UNK D_006F5150;
extern M2C_UNK D_006F5170;
extern f32 D_006F5190;
extern f32 D_006F5194;
extern f32 D_006F5198;
extern s8 D_0072D4A8;
extern s8 D_0072D4B0;
extern s8 D_0072D4B8;
extern M2C_UNK D_0073FB30;
extern s8 D_0073FCD0;
extern M2C_UNK D_0073FD10;
extern M2C_UNK D_0073FDB0;
extern s32 D_0073FDD0;
extern f32 D_0073FDD4;
extern s8 D_0073FE44;
extern M2C_UNK D_0073FE94;
extern s32 D_007726B8;
extern s32 D_007726BC;
extern M2C_UNK D_00772728;
extern M2C_UNK D_00772748;
extern M2C_UNK D_4A0;
extern M2C_UNK func_0029E7DC;
/*
Decompilation failure in function func_002812E0:
Found jr instruction at _chunk_585.s line 661, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00287D74:
Found jr instruction at _chunk_585.s line 2321, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0029F068:
Found jr instruction at _chunk_585.s line 7567, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_002A36FC:
Found jr instruction at _chunk_585.s line 9108, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_0028F0CC(void *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1)
{
  s128 *temp_v0;
  u8 sp[0x10];
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  *((s32 *) (((s8 *) arg0) + 4)) = arg2;
  *((f32 *) (((s8 *) arg0) + 8)) = fparg0;
  *((f32 *) (((s8 *) arg0) + 0xC)) = fparg1;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  if (D_00691FC8 == 0)
  {
    temp_v0 = func_0041B800(0x18);
    *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
    D_00691FC8 = temp_v0;
  }
  func_0028F2B8(D_00691FC8, arg0);
}
