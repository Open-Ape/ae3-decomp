#include "common.h"
#include "m2c_macros.h"

s32 D_0021498C(s32 arg0);                           /* extern */
s32 D_00217B3C(s32 arg0);                           /* extern */
s32 D_00217E38(s32 arg0);                           /* extern */
s32 D_00219CDC(s32 arg0);                           /* extern */
s32 D_0021A02C(s32 arg0);                           /* extern */
s32 D_00255E30(s32 arg0);                           /* extern */
s32 D_00511640(s32 arg0);                           /* extern */
s32 D_00511E24(s32 arg0);                           /* extern */
s32 D_00512088(s32 arg0);                           /* extern */
s32 GetTimerSystemTime();                           /* extern */
M2C_UNK _ZN15StatusMarshaler5applyEv(M2C_UNK *);    /* extern */
M2C_UNK _ZN16PlayStatusBackup8_restoreEb(s32, M2C_UNK); /* extern */
M2C_UNK _ZN16RemoraObjectImpl10updateAnimEv();      /* extern */
M2C_UNK _ZN8Animator7NodeSet7reserveEi(s32, s32);   /* extern */
M2C_UNK free(s32);                                  /* extern */
u32 func_00159C20();                                /* extern */
M2C_UNK func_0015DF6C(s32, s128 *);                 /* extern */
s32 func_001651E4(void *, s128, s128, s128, s128);  /* extern */
M2C_UNK func_00165220(void *);                      /* extern */
s32 func_001652A8(void *, M2C_UNK *);               /* extern */
M2C_UNK func_00165410(void *, f32);                 /* extern */
M2C_UNK func_0016563C(M2C_UNK *, s128 *, s128 *);   /* extern */
M2C_UNK func_001656F4(M2C_UNK);                     /* extern */
M2C_UNK func_00189CA4();                            /* extern */
s32 func_001DA880(M2C_UNK *, s32, s32, M2C_UNK);    /* extern */
s32 func_001DA940(M2C_UNK *, void *, void *, void *); /* extern */
s32 func_001DB074(M2C_UNK *, s32 *, void *, M2C_UNK); /* extern */
s32 func_001DB240(M2C_UNK *, void *, s32, s32);     /* extern */
M2C_UNK func_001DB6A4(M2C_UNK *, s32, s32 *);       /* extern */
M2C_UNK func_001DB798(M2C_UNK *, s32);              /* extern */
M2C_UNK func_001E744C(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7484(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7490(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7510(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7614(s32, s128, M2C_UNK);          /* extern */
M2C_UNK func_001E7708(s32, M2C_UNK);                /* extern */
s32 func_001E8BE8(M2C_UNK *, s128 *, s128 *, s128, s128); /* extern */
M2C_UNK func_001EA018(s128 *, s32, s32);            /* extern */
M2C_UNK func_001EAB00(M2C_UNK);                     /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_00207F78();                                /* extern */
s32 func_00207F84();                                /* extern */
M2C_UNK func_00209134();                            /* extern */
M2C_UNK func_0020AFB0();                            /* extern */
M2C_UNK func_0020B7D0();                            /* extern */
M2C_UNK func_0020C2F4(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0020C5CC(M2C_UNK);                     /* extern */
M2C_UNK func_0020D514(s128 *, f32);                 /* extern */
s32 func_0020D574(s32 arg0);                        /* extern */
M2C_UNK func_0020D70C(s128 *, s32, M2C_UNK, s128 *, s128, s128, f32, f32, f32, f32, f32, f32, f32); /* extern */
M2C_UNK func_0020D7F4(s128 *, s32, M2C_UNK, s128 *); /* extern */
u8 func_0020D8FC(s32, M2C_UNK, M2C_UNK *, u8, s128, s128); /* extern */
f32 func_0020D9C8(s32, M2C_UNK, M2C_UNK *, f32, s128, s128); /* extern */
s32 func_00218B28(s32 arg0);                        /* extern */
s32 func_00219810(s32 arg0);                        /* extern */
s32 func_00219BD8(s32 arg0);                        /* extern */
s32 func_00219BE0(s32 arg0);                        /* extern */
s32 func_00219C2C(s32 arg0);                        /* extern */
s32 func_00219C8C(s32 arg0);                        /* extern */
s32 func_00219D9C(s32 arg0);                        /* extern */
s32 func_00219DC4(s32 arg0);                        /* extern */
s32 func_00219DEC(s32 arg0);                        /* extern */
s32 func_00219E4C(s32 arg0);                        /* extern */
s32 func_0021A368(s32 arg0);                        /* extern */
M2C_UNK func_0021AEC0(s128 *, M2C_UNK, M2C_UNK);    /* extern */
s32 func_0021B3F8(void *);                          /* extern */
void *func_0021B404(void *, s32);                   /* extern */
s128 func_0021B458(void *, s32);                    /* extern */
f32 func_0021B468(s32);                             /* extern */
s32 func_0021B788(s32, M2C_UNK, M2C_UNK);           /* extern */
s32 func_0021C840(void *, s128 *, s128, s128);      /* extern */
M2C_UNK func_0021ED30();                            /* extern */
s32 func_0021F89C(s32, s32);                        /* extern */
void *func_0021F8B8(void *, s128);
M2C_UNK func_0021F8D0(s32, M2C_UNK **);             /* extern */
M2C_UNK func_0022051C(s32, M2C_UNK);                /* extern */
M2C_UNK func_00220994(void *, s32);                 /* extern */
M2C_UNK func_00220AA4(void *, s32, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00220C00(void *);                      /* extern */
M2C_UNK func_00220D5C(void *);                      /* extern */
s32 func_00220F60(void *, M2C_UNK);                 /* extern */
s32 func_00221030(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00222824(void *, s32, s128 *);         /* extern */
M2C_UNK func_002228EC(s128 *, s32, u32);            /* extern */
M2C_UNK func_00224984(void *);                      /* extern */
M2C_UNK func_002271BC(void *);                      /* extern */
M2C_UNK func_00229238(void *, s32, s128 *);         /* extern */
M2C_UNK func_00234EA8();                            /* extern */
s32 func_00236038();                                /* extern */
s32 func_00236928();                                /* extern */
M2C_UNK func_00236B78();                            /* extern */
M2C_UNK func_0023736C();                            /* extern */
M2C_UNK func_00237C64(M2C_UNK *);                   /* extern */
s32 func_002384A8();                                /* extern */
M2C_UNK func_00238A00();                            /* extern */
M2C_UNK func_00238AE8(M2C_UNK *);                   /* extern */
M2C_UNK func_00238EF4();                            /* extern */
M2C_UNK func_0023990C(s32, M2C_UNK *, M2C_UNK *, void *); /* extern */
s32 func_002399E8(s32, M2C_UNK, void **, M2C_UNK);  /* extern */
s32 func_00239A80(s32, void **);                    /* extern */
M2C_UNK func_0023A978(s32, M2C_UNK);                /* extern */
M2C_UNK func_0023B58C(void *);                      /* extern */
M2C_UNK func_0023BEA8(void *, s32);                 /* extern */
s32 func_0023C168(void *, s128 *);                  /* extern */
s32 func_0023C194(s32, s128 *, M2C_UNK);            /* extern */
M2C_UNK func_0023C1D8(s32, s32);                    /* extern */
M2C_UNK func_0023C41C(s32, s32, s32, f32);          /* extern */
M2C_UNK func_0023C6DC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_0023C860(s32, s32, f32);               /* extern */
M2C_UNK func_0023C87C(s32, s32, f32);               /* extern */
s32 func_0023CAA4(s32, M2C_UNK);                    /* extern */
void *func_0023CE90(void *);                        /* extern */
s32 func_0023CEF8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0023CF78(void *, s32);                 /* extern */
M2C_UNK func_0023D17C(s32, s128 *, s128 *, s32);    /* extern */
s32 func_0023DEC0(s32, s32 *);                      /* extern */
M2C_UNK func_0023ED80(s32, s128, s128);             /* extern */
M2C_UNK func_00240ADC(M2C_UNK **, s32, s128 *);     /* extern */
M2C_UNK func_00240E7C(s32, M2C_UNK *, M2C_UNK *, s32); /* extern */
M2C_UNK func_00240F30(s32, s32, s32, s32 *);        /* extern */
/* matching device: the definition takes the matrix by value; the ABI passes its address, so the call is the same. */
M2C_UNK func_00241230(s128 *, M2C_UNK *, M2C_UNK *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00242734(M2C_UNK *, void *, void *);   /* extern */
s32 func_00246664(s32);                             /* extern */
M2C_UNK func_0024721C();                            /* extern */
M2C_UNK func_002478EC(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, M2C_UNK, s128); /* extern */
M2C_UNK func_00247B8C(M2C_UNK *, s128, M2C_UNK, s128); /* extern */
M2C_UNK func_00247C1C(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00247C64(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00248070(M2C_UNK *, s128 *, M2C_UNK, f32); /* extern */
M2C_UNK func_00248AF4(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00248B10(M2C_UNK *, s32);              /* extern */
s32 func_0024CBFC(void *);                          /* extern */
M2C_UNK func_0024D858(s32 *, M2C_UNK **, s32, s32); /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DB10(void **);                     /* extern */
s32 func_0024DBAC(M2C_UNK *);                       /* extern */
M2C_UNK func_0024DC54(M2C_UNK *);                   /* extern */
s32 func_0024DC68(M2C_UNK *);                       /* extern */
s32 func_0024DC84(M2C_UNK *, s128 *);               /* extern */
s32 func_0024DC9C(M2C_UNK *, s128 *);               /* extern */
M2C_UNK func_0024E10C(M2C_UNK **, s32, M2C_UNK, s32); /* extern */
s32 func_0024F5F8(M2C_UNK);                         /* extern */
M2C_UNK func_0024FA04(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_002520F8(M2C_UNK);                     /* extern */
M2C_UNK func_00252924(M2C_UNK **);                  /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
void *func_00252CD8(s32, s32, s32);                   /* extern */
s32 func_00252E1C(s32);                             /* extern */
s32 func_00253074();                                /* extern */
s32 func_00253260(s32, void *);                     /* extern */
s32 func_00253390(s32, s32, M2C_UNK);               /* extern */
M2C_UNK func_00253580(M2C_UNK **);                  /* extern */
M2C_UNK func_002535D8(M2C_UNK **, s32, void *);     /* extern */
s32 func_00253680(M2C_UNK **);                      /* extern */
M2C_UNK *func_00253698(M2C_UNK **, s16);            /* extern */
s64 func_002538E8();                                /* extern */
M2C_UNK func_002540E4(void *, s128, s128, M2C_UNK, M2C_UNK); /* extern */
s32 *func_00254D28(M2C_UNK);                        /* extern */
M2C_UNK func_00254FF0(M2C_UNK *);                   /* extern */
s32 func_002559A0();                                /* extern */
M2C_UNK func_00255E98(M2C_UNK *);                   /* extern */
M2C_UNK func_00256F00(s32, s128, s128);             /* extern */
s32 func_00257080(void *, s32, s32);                /* extern */
M2C_UNK func_002573CC(void *);                      /* extern */
M2C_UNK func_0025744C(void *);                      /* extern */
M2C_UNK func_002578F0(void *);                      /* extern */
M2C_UNK func_002586B8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_002586C4(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_002586D0(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_002586F0(void *, M2C_UNK, f32);        /* extern */
M2C_UNK func_00258700(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_00258710(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0025872C(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00258748(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0025AD04(M2C_UNK **);                  /* extern */
M2C_UNK func_0025B1BC(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0(M2C_UNK *);                   /* extern */
M2C_UNK func_0025B9F4(void *, M2C_UNK **, M2C_UNK); /* extern */
s32 func_0025C450(s32);                             /* extern */
s32 func_0025C8D0(s128 *, M2C_UNK);                 /* extern */
M2C_UNK func_0025CC5C(s32 **, s128 *);              /* extern */
s32 *func_0025F0CC();                               /* extern */
M2C_UNK func_0025F3DC(s32 *, s32, M2C_UNK **, f32, f32); /* extern */
M2C_UNK func_0025F5DC(void ***, s32);               /* extern */
M2C_UNK func_002616F0(s32, f32);                    /* extern */
M2C_UNK func_00261EF8(M2C_UNK, M2C_UNK, s128 *, f32); /* extern */
M2C_UNK func_00264E10(void *, f32);                 /* extern */
M2C_UNK func_00264F60(s32, f32);                    /* extern */
M2C_UNK func_002650D8(s32, f32);                    /* extern */
void *func_00266EB8();                              /* extern */
M2C_UNK func_00267658();                            /* extern */
M2C_UNK **func_002689E8(s32, M2C_UNK);              /* extern */
M2C_UNK func_00269800(s32, s32, s32);               /* extern */
s32 func_0026A854(void *);                          /* extern */
s32 func_0026AC6C(s32);                             /* extern */
M2C_UNK func_0026AE00(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0026AE18(s32, s32);                    /* extern */
M2C_UNK func_0026B524(void *, M2C_UNK);             /* extern */
M2C_UNK func_0026B5B4(void *, void *, s32);         /* extern */
M2C_UNK func_0026BA4C(s128 *, s128, s128, s128);    /* extern */
M2C_UNK func_0026CB60(s32);                         /* extern */
M2C_UNK func_0026CF50(f32);                         /* extern */
M2C_UNK func_0026D030(M2C_UNK *);                   /* extern */
M2C_UNK func_0026D0D0(M2C_UNK *, s32);              /* extern */
s32 func_0026D120(M2C_UNK *);                       /* extern */
M2C_UNK **func_0026D214(M2C_UNK *, s32);            /* extern */
M2C_UNK func_0026DD4C(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026DDC8(M2C_UNK *);                   /* extern */
s32 func_0026DDF4(M2C_UNK **, M2C_UNK *);           /* extern */
M2C_UNK func_0026DF38(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0026E704(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026E7D8(M2C_UNK *, s32);              /* extern */
s32 func_0026E85C(M2C_UNK *);                       /* extern */
void *func_0026E880(M2C_UNK *, s32);                /* extern */
M2C_UNK func_0026EA64(M2C_UNK *);                   /* extern */
M2C_UNK func_0026F0A0();                            /* extern */
M2C_UNK func_0026F9A0(s128 *, M2C_UNK *, s32);      /* extern */
M2C_UNK func_0026FAC0(s32 *, s32);                  /* extern */
M2C_UNK func_0026FAE8(s32 *, s32, s32);             /* extern */
M2C_UNK func_002707C8();                            /* extern */
M2C_UNK *func_00271668();                           /* extern */
M2C_UNK *func_002716BC();                           /* extern */
M2C_UNK *func_00271710();                           /* extern */
M2C_UNK func_00272294(M2C_UNK **, s32);             /* extern */
void *func_00273BF8(void *, s32, u64, s64);         /* extern */
void *func_00274014(void *, s32 *);                 /* extern */
void *func_002740E4(void *, u64, M2C_UNK, s32);     /* extern */
M2C_UNK func_00274988(void *, M2C_UNK *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00274B30(u8 *, s32);                   /* extern */
M2C_UNK func_00275688(M2C_UNK **, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00275C90(M2C_UNK *);                   /* extern */
s32 func_00275ED4(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00276780(M2C_UNK **, void *);          /* extern */
M2C_UNK func_00276B68(void *, void *, u8, u32, f32); /* extern */
M2C_UNK func_00277118(void *, u32, f32);            /* extern */
f32 func_002773D4(void *, M2C_UNK, u32);            /* extern */
s32 func_0027745C(void *, u8, M2C_UNK, u32, f32);   /* extern */
void *func_0027757C(void *);                        /* extern */
s128 *func_0027759C(void *);                        /* extern */
s32 func_002775BC(void *);                          /* extern */
s32 func_002775DC(void *);                          /* extern */
M2C_UNK func_002782D0(void *);                      /* extern */
s32 func_002785B8(void *);                          /* extern */
M2C_UNK func_0027CE10(s32);                         /* extern */
M2C_UNK func_0027D5E4(s32);                         /* extern */
M2C_UNK func_0027D5FC(s32, s32);                    /* extern */
M2C_UNK func_0027EFE4(s32, s32);                    /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, s32);      /* extern */
M2C_UNK func_0027FF84(s32, s128 *, s32);            /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_002810DC(s32, s32);                    /* extern */
M2C_UNK func_002810F4(s32, s32);                    /* extern */
M2C_UNK func_002814A0(s32, void *, void *, void *); /* extern */
s32 func_00281870();                                /* extern */
void *func_002818B8(s32, s128 *, s128, s128);       /* extern */
s32 func_0028197C(s32, s128 *, s128, s128);         /* extern */
M2C_UNK func_002819B0(s32, s128 *, s128, s128);     /* extern */
M2C_UNK func_00283EA8();                            /* extern */
u64 func_00283F24();                                /* extern */
s64 func_00283F34();                                /* extern */
s32 func_00284178();                                /* extern */
M2C_UNK func_00284230(s8 *);                        /* extern */
M2C_UNK func_002856A8();                            /* extern */
M2C_UNK func_00285E60(s128 *, f32, f32);            /* extern */
M2C_UNK func_00286EA4(M2C_UNK);                     /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_002888D0();                            /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508(s32, M2C_UNK *);                  /* extern */
void *func_0028A8E8(s32, void *, s32);              /* extern */
M2C_UNK func_0028E6A4(s32);                         /* extern */
M2C_UNK func_0028E700(void *);                      /* extern */
M2C_UNK func_0028EA44(void *);                      /* extern */
M2C_UNK func_0028FFB0(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00290630(s32);                         /* extern */
void *func_00290E3C(s128 *);                        /* extern */
s32 func_00290EC4(void *, s128, s128);              /* extern */
void *func_00290F68(s32);                           /* extern */
M2C_UNK func_00291588();                            /* extern */
M2C_UNK func_00291918();                            /* extern */
M2C_UNK func_002929D8();                            /* extern */
M2C_UNK *func_0029BDFC();                           /* extern */
M2C_UNK func_0029D148();                            /* extern */
M2C_UNK func_002A1010();                            /* extern */
M2C_UNK func_002A2E54(M2C_UNK *);                   /* extern */
M2C_UNK func_002A88C0(void *, M2C_UNK *, M2C_UNK);  /* extern */
M2C_UNK func_002A8930(void *, M2C_UNK);             /* extern */
M2C_UNK func_002A8988(void *, f32, f32, f32);       /* extern */
M2C_UNK func_002A89A0(void *, M2C_UNK *, f32);      /* extern */
void *func_002A8FFC(void *, M2C_UNK *);             /* extern */
void *func_002A91D8(void *, M2C_UNK *);             /* extern */
M2C_UNK func_002C3FA4(s128 *, M2C_UNK, M2C_UNK, f32, f32, f32, f32); /* extern */
void *func_002EAA3C(void *);                        /* extern */
void *func_002EAADC(void *, u64, M2C_UNK, s32);     /* extern */
void *func_002EAC9C(void *, u64, M2C_UNK, s32);     /* extern */
M2C_UNK func_002EAEA4();                            /* extern */
M2C_UNK func_0030C798(M2C_UNK **, s32);             /* extern */
M2C_UNK func_00316D50();                            /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *, s128, s128, s128, s128); /* extern */
M2C_UNK func_0035E474(s32);                         /* extern */
M2C_UNK func_00362178(s128 *);                      /* extern */
M2C_UNK func_00363260(f32);                         /* extern */
M2C_UNK func_00363A68();                            /* extern */
M2C_UNK func_00363AA0();                            /* extern */
M2C_UNK func_00364890(s128 *);                      /* extern */
M2C_UNK func_00366010();                            /* extern */
M2C_UNK func_0036825C(s32);                         /* extern */
M2C_UNK func_0036C1F8(void *);                      /* extern */
M2C_UNK func_0036C308(void *);                      /* extern */
M2C_UNK func_0036C3B4(void *, s32, s32, M2C_UNK);   /* extern */
M2C_UNK func_0036CD2C();                            /* extern */
M2C_UNK func_0036D498(M2C_UNK *);                   /* extern */
M2C_UNK func_0036D610(M2C_UNK *, s128 *, M2C_UNK **); /* extern */
void **func_0036D6F4(M2C_UNK *, s128 *);            /* extern */
M2C_UNK func_0036D7FC(M2C_UNK *);                   /* extern */
M2C_UNK func_0036D8C8(M2C_UNK *, M2C_UNK **, M2C_UNK *); /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
void *func_0036F1EC(void *);                        /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_00371290(M2C_UNK *);                   /* extern */
M2C_UNK func_0037132C(M2C_UNK *);                   /* extern */
s32 func_003713C8(M2C_UNK *, s32);                  /* extern */
s32 func_003713F8(M2C_UNK *, s128 *);               /* extern */
M2C_UNK func_00371424(M2C_UNK *, s128 *, s32);      /* extern */
M2C_UNK func_003714A0(s128 *, M2C_UNK *, s128 *);   /* extern */
M2C_UNK func_003714F4(M2C_UNK *, s128 *, s128 *, s128, s128); /* extern */
M2C_UNK func_00371F70(void *);                      /* extern */
s32 func_003732FC(void *);                          /* extern */
M2C_UNK func_003767B4(void *);                      /* extern */
M2C_UNK func_0037CAAC(s32, void *);                 /* extern */
void **func_0037D348(f32);                          /* extern */
M2C_UNK func_003823F8(s128 *, s128 *, s128 *, s128 *, f32, f32, f32, f32); /* extern */
s32 func_0038AA78(void *, s32);                     /* extern */
M2C_UNK func_0038BE60(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0038C18C(M2C_UNK *);                   /* extern */
M2C_UNK func_0038D4FC(M2C_UNK *);                   /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038E364(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038EFC8(s32, f32);                    /* extern */
M2C_UNK func_0038F560(s32, f32);                    /* extern */
M2C_UNK func_003A5988(void *, s128 *, s128 *);      /* extern */
u32 func_003A6D00(void **);                         /* extern */
void **func_003A6D18(void **, u32);                 /* extern */
u32 func_003A6D88(s32);                             /* extern */
void **func_003A6DA0(s32, u32);                     /* extern */
u32 func_003A7028(s32);                             /* extern */
void **func_003A7040(s32, u32);                     /* extern */
void **func_003A7088(s32, void *);                  /* extern */
s32 func_003A70C0(s32, void *);                     /* extern */
s32 func_003A7168(s32, void *);                     /* extern */
u32 func_003A7238(s32);                             /* extern */
s32 func_003A7250(s32, u32);                        /* extern */
M2C_UNK *func_003A74F0(s32, s32);                   /* extern */
M2C_UNK func_003AC370(s32, s32, s32, f32);          /* extern */
M2C_UNK func_003AEEA8(s32, s32);                    /* extern */
M2C_UNK func_003AEF08(s32, s32, s32);               /* extern */
M2C_UNK func_003AF088(s32);                         /* extern */
s32 func_003AF1B8(void **);                         /* extern */
s32 func_003AF278(void **);                         /* extern */
M2C_UNK func_003AF2D8(void **, void *);             /* extern */
M2C_UNK func_003AF3B8(void **, void *);             /* extern */
M2C_UNK func_003AFC08(M2C_UNK *);                   /* extern */
void *func_003AFD98(void *, s32, M2C_UNK, s32);     /* extern */
void *func_003AFE58(void *, M2C_UNK, s32);          /* extern */
s32 func_003AFEA8(void *, s32);                     /* extern */
void *func_003B0A48(void *, s32, s32, s32);         /* extern */
M2C_UNK func_003B45E8(s32, s32, s32, void *, s32);       /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
M2C_UNK func_003B7708(s32, s32);                    /* extern */
s32 func_003B7738(s32);                             /* extern */
u32 func_003B7740(s32, M2C_UNK);                  /* extern */
M2C_UNK func_003B7798(s32, void *);                 /* extern */
s32 func_003B7A00(s32, M2C_UNK *, f32, s32 *, s32); /* extern */
void *func_003BAF48(s32);                           /* extern */
s128 *func_003BAF58(s32);                           /* extern */
s128 *func_003BAF68(s32);                           /* extern */
M2C_UNK func_003BAF78(s32);                         /* extern */
M2C_UNK func_003BD3F8(s32, s32, s32, f32);          /* extern */
M2C_UNK func_003BFED8(M2C_UNK *, s32 *, s128 *);    /* extern */
s32 func_003C4A10(M2C_UNK *, M2C_UNK *, s128 *, s128 *, s128, s128, s128, s128, s128, s128, s128); /* extern */
M2C_UNK func_003E5730(s128, M2C_UNK);               /* extern */
M2C_UNK *func_003E5C70(s128, M2C_UNK);              /* extern */
s32 func_003E69A0(s128, s32);                       /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3D8(s32 *);                       /* extern */
M2C_UNK **func_0041B800(M2C_UNK, M2C_UNK *);        /* extern */
s32 *func_0041B8B0(M2C_UNK);                        /* extern */
s32 func_00423B08(s32);                             /* extern */
M2C_UNK func_00428B80(M2C_UNK *);                   /* extern */
s32 func_0042D4C0(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_004415D8(s32, s32 *, M2C_UNK *);       /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
f32 func_0044BD5C(s128, s32);                       /* extern */
s128 func_0044BD80(s128, s32, f32, s128 *, s32, s128 *, s32); /* extern */
s32 func_0044BDD8(s128, s128);                      /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_0044C3DC(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0044D264(s128 *, M2C_UNK, M2C_UNK, M2C_UNK, s128, s128, s128, s128, s128, s128, s128, s128); /* extern */
M2C_UNK *func_0044E280(s32);                        /* extern */
M2C_UNK func_004526F8(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00462EF0(s32 *, M2C_UNK *);            /* extern */
M2C_UNK func_004630C8(s32 *, s32, void *);          /* extern */
M2C_UNK func_0046327C(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004632AC(s32, s32);                    /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(s32 *);                       /* extern */
M2C_UNK func_0049C150(void **);                     /* extern */
s32 func_004C9494(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_004E0EA0(void *);                      /* extern */
M2C_UNK func_004E15B0(void *);                      /* extern */
u16 *func_004E3C14(s32);                            /* extern */
M2C_UNK func_004E429C(void **, f32);                /* extern */
M2C_UNK func_004E442C(s32);                         /* extern */
M2C_UNK func_004E48C0(s32);                         /* extern */
M2C_UNK func_004E4AD4(s32);                         /* extern */
M2C_UNK func_004E4E58(s32);                         /* extern */
M2C_UNK func_004E4F60(s32);                         /* extern */
M2C_UNK func_004E5104(s32);                         /* extern */
M2C_UNK func_004E5238(s32);                         /* extern */
M2C_UNK func_004E5360(s32);                         /* extern */
M2C_UNK func_004E5468(s32);                         /* extern */
M2C_UNK func_004E5568(s32);                         /* extern */
M2C_UNK func_004E5644(s32 *);                       /* extern */
M2C_UNK func_004E5B04(s32 *);                       /* extern */
M2C_UNK func_004ED768(M2C_UNK *);                   /* extern */
M2C_UNK func_004F0A5C(s32);                         /* extern */
M2C_UNK func_004F24E4(s32 *, void *);               /* extern */
M2C_UNK func_004F2578(s32 *, void *);               /* extern */
M2C_UNK func_004FD6A4(void *, void *, s128 *);      /* extern */
M2C_UNK *func_004FDD54(void *, M2C_UNK *);          /* extern */
M2C_UNK func_004FDDFC(s32, s128 *);                 /* extern */
M2C_UNK func_004FE580(void *, s32 *, s32 *);        /* extern */
M2C_UNK func_00505B68(M2C_UNK **);                  /* extern */
M2C_UNK func_00505B90(M2C_UNK *);                   /* extern */
M2C_UNK func_00505BD4(M2C_UNK **);                  /* extern */
void *func_00508684(M2C_UNK *, void *);             /* extern */
M2C_UNK func_00509B70(M2C_UNK **, M2C_UNK *, s32, M2C_UNK *); /* extern */
M2C_UNK func_00509C10(M2C_UNK **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_00509CC8(M2C_UNK **, M2C_UNK *, M2C_UNK **); /* extern */
M2C_UNK func_00509FB0(void **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_0050A030(void **, M2C_UNK **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_0050A198(M2C_UNK **, M2C_UNK ***);     /* extern */
M2C_UNK func_0050A238(void *, s32, s32 *);          /* extern */
M2C_UNK func_0050ACD4(s32, s32 *);                  /* extern */
M2C_UNK func_0050B1E0(M2C_UNK **);                  /* extern */
M2C_UNK func_0050B274(s32);                         /* extern */
M2C_UNK func_0050B2C4(s32, M2C_UNK);                /* extern */
M2C_UNK ***func_0050B2E4(M2C_UNK *, M2C_UNK **);    /* extern */
M2C_UNK func_0050B3E8(s32 *, M2C_UNK *);            /* extern */
M2C_UNK func_0050B3F0(M2C_UNK **, void **);         /* extern */
M2C_UNK func_0050B3FC(M2C_UNK *);                   /* extern */
M2C_UNK func_0050BD38(void *, s32, void *);         /* extern */
M2C_UNK func_0050BF88(void *, s32, s32, f32, f32);  /* extern */
M2C_UNK func_0050CBB4(M2C_UNK *);                   /* extern */
M2C_UNK func_0050D1A4(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s8); /* extern */
M2C_UNK func_0050D1F8(void **, void **, M2C_UNK *); /* extern */
M2C_UNK func_0050D21C(void **, void **, M2C_UNK);   /* extern */
void **func_0050D2C4(void **, u32);                 /* extern */
s32 func_0051143C(s32 arg0);                        /* extern */
s32 func_00511444(s32 arg0);                        /* extern */
s32 func_00511590(s32 arg0);                        /* extern */
s32 func_00511674(s32 arg0);                        /* extern */
s32 func_00511ED0(s32 arg0);                        /* extern */
s32 func_00511F30(s32 arg0);                        /* extern */
s32 func_00511FB0(s32 arg0);                        /* extern */
s32 func_00511FD8(s32 arg0);                        /* extern */
s32 func_00512000(s32 arg0);                        /* extern */
M2C_UNK func_00512438(s32, void *);                 /* extern */
M2C_UNK func_00512A40(s32, f32);                    /* extern */
M2C_UNK func_00512CCC(s32, f32);                    /* extern */
s32 func_005136FC(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_00514198(M2C_UNK *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_0051469C(s32);                         /* extern */
M2C_UNK func_00515B70(M2C_UNK *, s32, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00516010(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00516044(M2C_UNK *, void *, M2C_UNK);  /* extern */
M2C_UNK func_00517120(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00517168(void *, M2C_UNK *, s128 *);   /* extern */
M2C_UNK func_005174E8(M2C_UNK *, s128 *, s128 *);   /* extern */
M2C_UNK func_00517548(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005175BC(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_005175CC(void *, M2C_UNK);             /* extern */
M2C_UNK func_00517718(void *, s128 *);              /* extern */
M2C_UNK func_00517788(M2C_UNK32 *, u8, u8);         /* extern */
M2C_UNK func_0051785C(void *, void *, s32);         /* extern */
M2C_UNK func_00518060(M2C_UNK *, s32 *);            /* extern */
M2C_UNK func_005180B8(M2C_UNK *, s32 *);            /* extern */
M2C_UNK func_00518128(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00518778(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00519868(void *, void **, void *);     /* extern */
s32 func_00519C1C();                                /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
s32 func_00626D00(M2C_UNK **, u32, M2C_UNK);        /* extern */
M2C_UNK func_00626D48(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_00626EF0(M2C_UNK **);                  /* extern */
M2C_UNK func_00626FB0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627038(M2C_UNK **, M2C_UNK **, u32, s32); /* extern */
M2C_UNK func_00627128(M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_006271F8(M2C_UNK **);                  /* extern */
M2C_UNK func_00627248(M2C_UNK **, s8 *, s32);       /* extern */
M2C_UNK func_00627550(M2C_UNK **, void *);          /* extern */
M2C_UNK func_00627600(M2C_UNK **, s8 *, s32);       /* extern */
M2C_UNK func_00627718(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627BC8(M2C_UNK **, M2C_UNK **);      /* extern */
s32 func_00627D60(M2C_UNK **, s8 *, s32, s32);      /* extern */
s32 func_00627E60(M2C_UNK **, void *);              /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */
s32 lua_gettop(s128, s128);                         /* extern */
M2C_UNK lua_pushcclosure(M2C_UNK *, s32 (*)(s32), M2C_UNK); /* extern */
M2C_UNK lua_pushlightuserdata(s128, s32);           /* extern */
M2C_UNK lua_pushnil(s128);                          /* extern */
M2C_UNK lua_pushstring(M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK lua_settable(M2C_UNK *, M2C_UNK);           /* extern */
s32 lua_toboolean(s128, M2C_UNK);                   /* extern */
s32 lua_type(s128, M2C_UNK);                        /* extern */
M2C_UNK *malloc(s32);                               /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK sprintf(s128 *, M2C_UNK *, u32);            /* extern */
s32 strcmp(M2C_UNK *, s128 *, s32, s32);            /* extern */
s32 strlen(s8 *);                                   /* extern */
s32 strncmp(void *, M2C_UNK *, M2C_UNK);            /* extern */
void func_0025BFE0(M2C_UNK **arg0, s32 arg1, s32 arg2, s32 arg3); /* static */
void func_0026706C(s32 arg0);                       /* static */
void func_002782E0(void *arg0, s32 arg1);           /* static */
extern M2C_UNK D_002201C8;
extern f32 D_00635484;
extern f32 D_00635488;
extern u8 D_006354D0;
extern u8 D_006354F7;
extern u8 D_00647930;
extern s32 D_00647B80;
extern M2C_UNK D_00647B98;
extern void **D_00647BA0;
extern void *D_00647BA4;
extern s32 D_00647BAC;
extern s32 D_00647BB0;
extern s32 D_00647BB4;
extern s32 D_00647BB8;
extern s32 D_00647BBC;
extern s32 *D_00647BC0;
extern s32 *D_00647BC4;
extern s32 *D_00647BC8;
extern M2C_UNK D_00647C40;
extern M2C_UNK *D_00647C60;
extern M2C_UNK *D_00647C68;
extern M2C_UNK *D_00647C6C;
extern M2C_UNK *D_00647C70;
extern M2C_UNK *D_00647C74;
extern M2C_UNK *D_00647C78;
extern M2C_UNK *D_00647C7C;
extern M2C_UNK *D_00647C80;
extern M2C_UNK *D_00647C84;
extern M2C_UNK *D_00647C88;
extern M2C_UNK D_00647C98;
extern s32 D_00647CAC;
extern M2C_UNK D_006487A8;
extern u8 D_006490C4;
extern u8 D_006490D0;
extern M2C_UNK D_00649310;
extern M2C_UNK D_00649350;
extern s32 D_00649390;
extern s32 D_00649394;
extern M2C_UNK *D_006493C8;
extern void *D_00649434;
extern void *D_0064943C;
extern M2C_UNK **D_0064968C;
extern void *D_00649690;
extern s32 D_006496D8;
extern M2C_UNK D_006496E0;
extern M2C_UNK D_006496F8;
extern s32 D_00649710;
extern void *D_00649728;
extern s32 D_00649910;
extern s32 D_006499D4;
extern M2C_UNK **D_00649D60;
extern u32 D_00649DC4;
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern M2C_UNK **D_00696C80;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00699D38;
extern M2C_UNK D_006AE788;
extern M2C_UNK D_006AEFD0;
extern M2C_UNK D_006AEFE8;
extern M2C_UNK D_006AF000;
extern M2C_UNK D_006AF328;
extern M2C_UNK D_006AF3B0;
extern M2C_UNK D_006AF430;
extern M2C_UNK D_006AF4B0;
extern s128 D_006E0AB8;
extern s128 D_006E0AC0;
extern s128 D_006E0AD0;
extern M2C_UNK D_006E0AF0;
extern M2C_UNK D_006E0F90;
extern s128 D_006E1040;
extern s128 D_006E12F0;
extern M2C_UNK D_006E1658;
extern s128 D_006E1668;
extern s128 D_006E1678;
extern s128 D_006E1688;
extern s128 D_006E1698;
extern s128 D_006E16A8;
extern M2C_UNK D_006E16B8;
extern M2C_UNK D_006E18B0;
extern M2C_UNK D_006E18C0;
extern M2C_UNK D_006E18D0;
extern s128 D_006E1A28;
extern s128 D_006E1A38;
extern s128 D_006E1B50;
extern M2C_UNK D_006E1C50;
extern M2C_UNK D_006E1C88;
extern M2C_UNK D_006E1CE0;
extern M2C_UNK D_006E1CF0;
extern s128 D_006E1D00;
extern M2C_UNK D_006E1D10;
extern M2C_UNK D_006E1D20;
extern f32 D_006E1D30;
extern f32 D_006E1D34;
extern s128 D_006E1D60;
extern s128 D_006E1D68;
extern M2C_UNK D_006E1D78;
extern M2C_UNK D_006E1D88;
extern f32 D_006E1D94;
extern M2C_UNK D_006E1DA0;
extern M2C_UNK D_006E1DC0;
extern M2C_UNK D_006E1E68;
extern M2C_UNK D_006E1E78;
extern M2C_UNK D_006E1E80;
extern M2C_UNK D_006E1E88;
extern M2C_UNK D_006E2DB0;
extern M2C_UNK D_006E2F68;
extern s128 D_006E3040;
extern M2C_UNK D_006E3050;
extern M2C_UNK D_006E3058;
extern M2C_UNK D_006E3060;
extern M2C_UNK D_006E3068;
extern M2C_UNK D_006E3070;
extern M2C_UNK D_006E3078;
extern M2C_UNK D_006E3088;
extern f32 D_006E3094;
extern f32 D_006E3098;
extern f32 D_006E309C;
extern f32 D_006E30A0;
extern f32 D_006E30A4;
extern M2C_UNK D_006E31A8;
extern M2C_UNK D_006E31B0;
extern M2C_UNK D_006E31B8;
extern M2C_UNK D_006E31C0;
extern M2C_UNK D_006E31C8;
extern M2C_UNK D_006E31D0;
extern M2C_UNK D_006E31E8;
extern M2C_UNK D_006E31F8;
extern M2C_UNK D_006E3208;
extern M2C_UNK D_006E3220;
extern M2C_UNK D_006E3238;
extern M2C_UNK D_006E3250;
extern M2C_UNK D_006E3260;
extern M2C_UNK D_006E3270;
extern M2C_UNK D_006E3280;
extern M2C_UNK D_006E3290;
extern M2C_UNK D_006E32A0;
extern M2C_UNK D_006E32B0;
extern f32 D_006E3E34;
extern f32 D_006E3E7C;
extern f32 D_006E3E8C;
extern f32 D_006E3E90;
extern f32 D_006E3E94;
extern f32 D_006E3F2C;
extern f32 D_006E4004;
extern f32 D_006E4008;
extern f32 D_006E47E4;
extern f32 D_006E4804;
extern f32 D_006E4808;
extern f32 D_006E480C;
extern f32 D_006E4810;
extern f32 D_006E4814;
extern f32 D_006E4818;
extern f32 D_006E481C;
extern f32 D_006E4824;
extern M2C_UNK D_006E4EB0;
extern M2C_UNK D_006E4EC0;
extern M2C_UNK D_006E4ED0;
extern M2C_UNK D_006E4FF8;
extern M2C_UNK D_006E5048;
extern M2C_UNK D_006E5058;
extern M2C_UNK D_006E5068;
extern f32 D_006E507C;
extern f32 D_006E5080;
extern f32 D_006E5084;
extern f32 D_006E5088;
extern M2C_UNK D_006E5150;
extern M2C_UNK D_006E5160;
extern M2C_UNK D_006E52B8;
extern s128 D_006E5300;
extern s128 D_006E5350;
extern M2C_UNK D_006E53D8;
extern f32 D_006E543C;
extern M2C_UNK D_006E5568;
extern f32 D_006E5620;
extern M2C_UNK D_006E5780;
extern M2C_UNK D_006E5868;
extern f32 D_006E5C7C;
extern M2C_UNK D_006E7260;
extern M2C_UNK D_006E7300;
extern M2C_UNK D_006E7320;
extern M2C_UNK D_006E7340;
extern M2C_UNK D_006E7360;
extern M2C_UNK D_006E7380;
extern s128 D_006E7388;
extern s128 D_006E7398;
extern s128 D_006E73A8;
extern s128 D_006E73B8;
extern M2C_UNK D_006E73C8;
extern s128 D_006E73D8;
extern f32 D_006E73E4;
extern M2C_UNK D_006E7F20;
extern M2C_UNK D_006E7F28;
extern M2C_UNK D_006E7F40;
extern M2C_UNK D_006E7F60;
extern M2C_UNK D_006E7F80;
extern M2C_UNK D_006E7FA0;
extern M2C_UNK D_006E89E0;
extern M2C_UNK D_006E8A00;
extern M2C_UNK D_006E8A20;
extern M2C_UNK D_006E8A40;
extern M2C_UNK D_006E9170;
extern M2C_UNK D_006E9190;
extern M2C_UNK D_006E91B0;
extern M2C_UNK D_006E91D0;
extern M2C_UNK D_006E91F0;
extern M2C_UNK D_006E9210;
extern M2C_UNK D_006E9268;
extern M2C_UNK D_006E97C0;
extern M2C_UNK D_006E97E0;
extern M2C_UNK D_006E9800;
extern M2C_UNK D_006E9820;
extern M2C_UNK D_006E9840;
extern M2C_UNK D_006E9860;
extern M2C_UNK D_006E9880;
extern M2C_UNK D_006E98A0;
extern M2C_UNK D_006E98C0;
extern M2C_UNK D_006E98E0;
extern M2C_UNK D_006E9900;
extern M2C_UNK D_006E9920;
extern M2C_UNK D_006E9940;
extern M2C_UNK D_006E9960;
extern M2C_UNK D_006E9980;
extern M2C_UNK D_006E99A0;
extern M2C_UNK D_006E99C0;
extern M2C_UNK D_006E99E0;
extern f32 D_006EA38C;
extern f32 D_006EA390;
extern f32 D_006EA394;
extern f32 D_006EA398;
extern s128 D_006EA4F0;
extern s128 D_006EA500;
extern s128 D_006EA508;
extern M2C_UNK D_006EA510;
extern M2C_UNK D_006EA518;
extern s128 D_006EA520;
extern s128 D_006EA528;
extern M2C_UNK D_006EA538;
extern s128 D_006EA540;
extern M2C_UNK D_006EA548;
extern M2C_UNK D_006EA550;
extern M2C_UNK D_006EA558;
extern M2C_UNK D_006EA560;
extern M2C_UNK D_006EA568;
extern f32 D_006EA694;
extern f32 D_006EA6EC;
extern f32 D_006EA6F4;
extern f32 D_006EA6FC;
extern f32 D_006EA700;
extern f32 D_006EA710;
extern f32 D_006EA714;
extern M2C_UNK D_006EA748;
extern M2C_UNK D_006EA750;
extern M2C_UNK D_006EA788;
extern f32 D_006EAE34;
extern f32 D_006EAE38;
extern f32 D_006EAE3C;
extern f32 D_006EAE40;
extern M2C_UNK D_006EB198;
extern s8 D_006EB1D8;
extern M2C_UNK D_006EB1E0;
extern s8 D_006EB210;
extern M2C_UNK D_006EB218;
extern f32 D_006EB908;
extern M2C_UNK D_006EBA78;
extern M2C_UNK D_006EBAB8;
extern M2C_UNK D_006EBC10;
extern M2C_UNK D_006EBC30;
extern M2C_UNK D_006EBC50;
extern M2C_UNK D_006EBC70;
extern M2C_UNK D_006EBD60;
extern M2C_UNK D_006EBF30;
extern M2C_UNK D_006EBF38;
extern M2C_UNK D_006EBF48;
extern M2C_UNK D_006EBF58;
extern M2C_UNK D_006EBF68;
extern M2C_UNK D_006EBF78;
extern M2C_UNK D_006EBF88;
extern M2C_UNK D_006EBF98;
extern M2C_UNK D_006EBFB0;
extern M2C_UNK D_006EBFC8;
extern M2C_UNK D_006EBFE0;
extern M2C_UNK D_006EBFF8;
extern M2C_UNK D_006EC3C8;
extern M2C_UNK D_006EC3D8;
extern f32 D_006EC3EC;
extern M2C_UNK D_006EC3F0;
extern M2C_UNK D_006EC430;
extern M2C_UNK D_006EC440;
extern f32 D_006EC44C;
extern f32 D_006EC450;
extern f32 D_006EC454;
extern f32 D_006EC458;
extern M2C_UNK D_006EC540;
extern M2C_UNK D_006EC550;
extern f32 D_006EC558;
extern f32 D_006EC55C;
extern f32 D_006EC560;
extern f32 D_006EC564;
extern f32 D_006EC568;
extern f32 D_006EC56C;
extern M2C_UNK D_006EC570;
extern M2C_UNK D_006EC580;
extern f32 D_006EC59C;
extern f32 D_006EC5A0;
extern f32 D_006EC5A4;
extern f32 D_006EC5A8;
extern M2C_UNK D_006EC638;
extern M2C_UNK D_006EC648;
extern M2C_UNK D_006EC650;
extern M2C_UNK D_006EC658;
extern M2C_UNK D_006EC660;
extern M2C_UNK D_006EC678;
extern M2C_UNK D_006EC690;
extern M2C_UNK D_006EC6A8;
extern M2C_UNK D_006EC6C0;
extern M2C_UNK D_006EC6D8;
extern M2C_UNK D_006EC6F0;
extern M2C_UNK D_006EC708;
extern M2C_UNK D_006EC720;
extern M2C_UNK D_006EC738;
extern M2C_UNK D_006EC750;
extern M2C_UNK D_006EC768;
extern M2C_UNK D_006EC778;
extern M2C_UNK D_006EC790;
extern M2C_UNK D_006EC7A0;
extern M2C_UNK D_006EC7B0;
extern M2C_UNK D_006EC7C8;
extern M2C_UNK D_006EC7E0;
extern M2C_UNK D_006EC7F8;
extern M2C_UNK D_006EC810;
extern M2C_UNK D_006EC828;
extern M2C_UNK D_006EC838;
extern M2C_UNK D_006EC850;
extern M2C_UNK D_006EC868;
extern M2C_UNK D_006EC878;
extern M2C_UNK D_006EC890;
extern M2C_UNK D_006EC8A0;
extern M2C_UNK D_006EC8B0;
extern M2C_UNK D_006EC8C0;
extern M2C_UNK D_006EC8D8;
extern M2C_UNK D_006ECD10;
extern M2C_UNK D_006ECD30;
extern M2C_UNK D_006ECD38;
extern M2C_UNK D_006ECD40;
extern M2C_UNK D_006ECD48;
extern M2C_UNK D_006ECD50;
extern M2C_UNK D_006ECD58;
extern M2C_UNK D_006ECD60;
extern M2C_UNK D_006ECD68;
extern M2C_UNK D_006ECD70;
extern M2C_UNK D_006ECD78;
extern M2C_UNK D_006ECD80;
extern M2C_UNK D_006ECD88;
extern M2C_UNK D_006ECD98;
extern f32 D_006ECDD0;
extern f32 D_006ECDD4;
extern M2C_UNK D_006ECDD8;
extern M2C_UNK D_006ECE20;
extern M2C_UNK D_006ECE40;
extern M2C_UNK D_006ECE58;
extern M2C_UNK D_006ED148;
extern M2C_UNK D_006ED158;
extern M2C_UNK D_006ED168;
extern M2C_UNK D_006ED178;
extern M2C_UNK D_006ED188;
extern M2C_UNK D_006ED198;
extern M2C_UNK D_006ED1B0;
extern M2C_UNK D_006ED1C0;
extern M2C_UNK D_006ED1D0;
extern M2C_UNK D_006ED1E0;
extern M2C_UNK D_006ED1F0;
extern M2C_UNK D_006ED208;
extern M2C_UNK D_006ED218;
extern M2C_UNK D_006ED228;
extern M2C_UNK D_006ED238;
extern M2C_UNK D_006ED248;
extern M2C_UNK D_006ED258;
extern M2C_UNK D_006ED268;
extern M2C_UNK D_006ED278;
extern M2C_UNK D_006ED288;
extern M2C_UNK D_006ED298;
extern M2C_UNK D_006ED2A8;
extern M2C_UNK D_006ED2B8;
extern M2C_UNK D_006ED2C8;
extern M2C_UNK D_006ED2D8;
extern M2C_UNK D_006ED2E8;
extern M2C_UNK D_006ED300;
extern M2C_UNK D_006ED318;
extern M2C_UNK D_006ED330;
extern M2C_UNK D_006ED338;
extern M2C_UNK D_006ED348;
extern M2C_UNK D_006ED358;
extern M2C_UNK D_006ED368;
extern M2C_UNK D_006ED370;
extern M2C_UNK D_006ED388;
extern M2C_UNK D_006ED3A0;
extern M2C_UNK D_006ED3B0;
extern M2C_UNK D_006ED400;
extern M2C_UNK D_006ED440;
extern M2C_UNK D_006ED450;
extern M2C_UNK D_006ED480;
extern M2C_UNK D_006ED4A0;
extern M2C_UNK D_006ED4C0;
extern M2C_UNK D_006ED4C8;
extern M2C_UNK D_006ED4E0;
extern M2C_UNK D_006ED4F0;
extern M2C_UNK D_006ED500;
extern M2C_UNK D_006ED740;
extern f32 D_006ED748;
extern M2C_UNK D_006ED758;
extern f32 D_006ED768;
extern f32 D_006ED780;
extern f32 D_006ED78C;
extern f32 D_006ED7A4;
extern f32 D_006ED7B4;
extern f32 D_006ED7B8;
extern f32 D_006ED824;
extern f32 D_006ED860;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_0072C7A0;
extern s8 D_0072D3A0;
extern M2C_UNK D_0072D418;
extern s8 D_0072D420;
extern s8 D_0072D428;
extern s8 D_0072D430;
extern M2C_UNK D_0072D448;
extern s8 D_0072D450;
extern M2C_UNK D_0072D458;
extern M2C_UNK D_0072D468;
extern s8 D_0072D470;
extern s32 D_0073B4FC;
extern s32 D_0073B500;
extern u8 D_0073B504;
extern s8 D_0073B598;
extern s8 D_0073B5A0;
extern s8 D_0073B5A8;
extern f32 D_0073B5B0;
extern s128 D_0073B5C0;
extern s128 D_0073B5D0;
extern s128 D_0073B5E0;
extern s8 D_0073B654;
extern s32 D_0073B6B0;
extern s8 D_0073B930;
extern s8 D_0073B938;
extern s8 D_0073B940;
extern s128 D_0073B950;
extern s128 D_0073B960;
extern s128 D_0073B970;
extern void *D_0073B984;
extern s32 D_0073BD08;
extern s32 D_0073BD0C;
extern M2C_UNK D_0073F210;
extern s8 D_0073F211;
extern f32 D_0073F230;
extern s32 D_0073F234;
extern s32 D_0073F238;
extern M2C_UNK D_00771798;
extern M2C_UNK D_007725D0;
extern M2C_UNK D_007725E0;
extern M2C_UNK D_00772900;
extern M2C_UNK func_00247364;
extern M2C_UNK func_00247384;
extern M2C_UNK func_0025D474;

typedef union { s128 q[4]; u16 h[32]; } Q4_92DC;
s32 func_002692DC(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x40];
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_s4;
    s32 temp_t4;
    s32 var_s0;
    s32 var_t3;
    u16 *temp_t6;
    u16 *var_t5;
    u16 temp_t6_2;
    void *temp_a0;
    void *temp_s0;
    void *temp_t6_3;
    void *var_v0;

    temp_s4 = arg2 & 0xFF;
    if (M2C_FIELD(arg0, u8 *, 0x34) == 0) {
        _ZN16RemoraObjectImpl10updateAnimEv();
    }
    temp_s2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 4);
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0xFC);
    func_003AEEA8(temp_s2, M2C_FIELD(arg0, s32 *, 0x2C));
    func_003AEF08(temp_s2, M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, s32 *, 0x2C));
    var_v0 = func_0023CE90(temp_s0);
    temp_t6 = M2C_FIELD(arg0, u16 **, 0x3C);
    for (var_t3 = 0; var_t3 < *temp_t6; var_t3++) {
        temp_t6_2 = temp_t6[var_t3 + 1];
        if (temp_t6_2 != 0xFFFF) {
            temp_t6_3 = (void *)((temp_t6_2 << 6) + M2C_FIELD(arg0, s32 *, 0x30));
            *(Q4_92DC *)temp_t6_3 = *(Q4_92DC *)var_v0;
        }
        var_v0 = (u8 *)var_v0 + 0x40;
    }
    func_0026B5B4(sp, M2C_FIELD(arg0, void **, 0x20), temp_s4);
    if (M2C_FIELD(arg0, u8 *, 0x35) != 0) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x20);
        var_s0 = 0;
        if (M2C_FIELD(temp_a0, s32 *, 0x110) != 0) {
            if (func_0026AC6C(func_0026A854(temp_a0)) != 0) {
                var_s0 = temp_s2;
                func_0026AE00(func_0026A854(M2C_FIELD(arg0, void **, 0x20)), temp_s2, 0);
            }
        }
        func_003B45E8(arg1, temp_s2, M2C_FIELD(arg0, s32 *, 0x30), sp, 0);
        if (var_s0 != 0) {
            func_0026AE18(func_0026A854(M2C_FIELD(arg0, void **, 0x20)), var_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x28);
    if (temp_a0_2 != 0) {
        func_00269800(temp_a0_2, arg1, temp_s4);
    }
    return 1;
}
