#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_0061A324 (.L0061A394). */
/* Warning: missing "jr $ra" in last block of func_0061A42C (.L0061A49C). */
/* Warning: missing "jr $ra" in last block of func_0061A6F4 (.L0061A764). */
/* Warning: missing "jr $ra" in last block of func_0061A7FC (.L0061A86C). */
/* Warning: missing "jr $ra" in last block of func_0061C7F4 (.L0061C844). */
/* Warning: missing "jr $ra" in last block of func_0061C8CC (.L0061C91C). */
s64 fptodp(f32);                                    /* extern */
M2C_UNK free(s32);                                  /* extern */
s32 func_001651E4(M2C_UNK *);                       /* extern */
void *func_001652A8(M2C_UNK *);                     /* extern */
M2C_UNK func_00165578(M2C_UNK *, s128 *, M2C_UNK);  /* extern */
s32 func_001815AC();                                /* extern */
M2C_UNK func_001818A8(void *, s128 *);              /* extern */
s32 func_00187E30(void *, M2C_UNK **, M2C_UNK);     /* extern */
void *func_0018AF68(s32);                           /* extern */
M2C_UNK func_001E0D74(s32, M2C_UNK *);              /* extern */
s32 func_001E11E8(M2C_UNK *);                       /* extern */
M2C_UNK func_001EE420();                            /* extern */
M2C_UNK func_0020AD90(s32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0020AF68(void *);                      /* extern */
M2C_UNK func_0020B0E4(s32);                         /* extern */
M2C_UNK func_0020B114();                            /* extern */
void **func_0020B130(s128 *);                       /* extern */
void **func_0020B150(void *);                       /* extern */
M2C_UNK func_0020B3F4(s32, void **);                /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0020BD78(s128 *, M2C_UNK, f32);        /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
void **func_00221644(M2C_UNK);                      /* extern */
s32 func_00221668(void **);                         /* extern */
s32 func_0023C168(s32, s128 *);                     /* extern */
M2C_UNK func_0023C3D8(s32, void *);                 /* extern */
M2C_UNK func_0023C898(s32, f32);                    /* extern */
s32 func_0023CAA4(s32, M2C_UNK);                    /* extern */
f32 func_0023CAC8(s32, M2C_UNK, s128 *);            /* extern */
f32 func_0023CAE8(s32, M2C_UNK);                    /* extern */
s32 func_0023CDB4(s32);                             /* extern */
M2C_UNK func_0023CF80(s32);                         /* extern */
M2C_UNK func_002460A0(s32, void *);                 /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247C1C(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00247CF4(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
s32 func_00256444(s32, s128 *);                     /* extern */
M2C_UNK func_00256490(s32, s32, s128 *);            /* extern */
M2C_UNK func_0025E844(s32, void *, M2C_UNK, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_00267F8C(void *, s128 *);              /* extern */
s32 func_002689F8(void *);                          /* extern */
s32 func_00268A50(void *);                          /* extern */
s32 func_00268AA4(s32);                             /* extern */
M2C_UNK func_00268B04(void *, f32);                 /* extern */
M2C_UNK func_0026B5B4(s128 *, void *, M2C_UNK);     /* extern */
M2C_UNK func_0026ED90();                            /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_002721C4(s128 *, s32);                 /* extern */
s32 func_0027240C(s32, void *);                     /* extern */
s128 *func_00275FF8(s32);                           /* extern */
s32 func_00276380(s32, void *, M2C_UNK, s128, s128); /* extern */
s32 func_002764E4(s32);                             /* extern */
M2C_UNK func_00278014(s32);                         /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C(s32, void *, s128, s128);         /* extern */
M2C_UNK func_0028572C(M2C_UNK, s128, s128 *, s128); /* extern */
M2C_UNK func_00285774(M2C_UNK, s128, void *, s32, f32); /* extern */
M2C_UNK func_00285C44(s32, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00285C7C(s32, M2C_UNK);                /* extern */
M2C_UNK func_00285EEC(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
M2C_UNK func_0028FA34(M2C_UNK, s128 *, f32, f32, s128, s128); /* extern */
M2C_UNK func_0029023C(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002906C8(s128 *, s32, void *);         /* extern */
s32 func_003216BC();                                /* extern */
void **func_0032D214(s128);                         /* extern */
s128 *func_00359E74(s128 *, M2C_UNK);               /* extern */
s128 *func_00359F44(s128 *, s128 *);                /* extern */
M2C_UNK func_0035A17C(void *);                      /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_0035C44C(s32, f32);                    /* extern */
s32 func_00362178(s128 *, s128, s128);              /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0036252C(M2C_UNK *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
f32 func_0036721C(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0036DA14(f32);                         /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
s32 func_003713F8(s32, s128 *);                     /* extern */
M2C_UNK func_00371424(s32, void *, M2C_UNK);        /* extern */
M2C_UNK func_003714F4(s32, void *, s32);            /* extern */
M2C_UNK func_00372360(s32, void *);                 /* extern */
M2C_UNK func_00375E28(void *, s128 *);              /* extern */
M2C_UNK func_0037744C();                            /* extern */
M2C_UNK func_00378100(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_00378190(void *);                      /* extern */
M2C_UNK func_003781D0(void *, M2C_UNK **);          /* extern */
M2C_UNK func_00378578(s128 *, s32, M2C_UNK);        /* extern */
M2C_UNK func_003785C8(s32);                         /* extern */
M2C_UNK func_00378640(s32);                         /* extern */
M2C_UNK func_00378678(s32);                         /* extern */
M2C_UNK func_00378728(s32);                         /* extern */
M2C_UNK func_003787E8(s32, void **, s32, M2C_UNK);  /* extern */
M2C_UNK func_00378974(s128 *, s32);                 /* extern */
M2C_UNK func_00378B3C(void *);                      /* extern */
M2C_UNK func_00378B88(void *);                      /* extern */
M2C_UNK func_00379150(s128, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK func_003794F8(M2C_UNK, M2C_UNK, f32);       /* extern */
M2C_UNK func_00379864(s128 *);                      /* extern */
M2C_UNK func_00379EF8(void *, M2C_UNK, M2C_UNK);    /* extern */
s128 *func_0037A0B8(void *);                        /* extern */
s128 *func_0037A1CC(void *);                        /* extern */
M2C_UNK func_0037A450(void *, f32, f32);            /* extern */
M2C_UNK func_0037A598(s128, M2C_UNK *, s128 *, s128 *, s64, void *); /* extern */
M2C_UNK func_0037A6DC(M2C_UNK **, f32);             /* extern */
f32 func_0037A6E4(void *, M2C_UNK *);               /* extern */
M2C_UNK func_0037A738(void *, f32);                 /* extern */
void **func_0037A780(void *);                       /* extern */
M2C_UNK func_0037A788(void *);                      /* extern */
s32 func_0037A7AC();                                /* extern */
void **func_0037A8AC(void **);                      /* extern */
s128 func_0037A948();                               /* extern */
M2C_UNK func_0037A974(s128);                        /* extern */
M2C_UNK func_0037AC30(s128 *, s128 *, s128 *);      /* extern */
M2C_UNK func_0037B064(void *);                      /* extern */
s32 func_0037B2D4(void *, M2C_UNK *);               /* extern */
M2C_UNK func_0037B4E8(void *);                      /* extern */
M2C_UNK func_0037B540(void *, void *);              /* extern */
f32 func_0037B960(M2C_UNK *, f32);                  /* extern */
s32 func_0037BA5C(M2C_UNK *, M2C_UNK);              /* extern */
s32 func_0037BBAC(M2C_UNK *);                       /* extern */
M2C_UNK func_0037BDC8(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0037C0D8(M2C_UNK);                     /* extern */
M2C_UNK func_0037C384(void *);                      /* extern */
M2C_UNK func_0037C62C(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_0037C7A0(s32);                             /* extern */
M2C_UNK func_0037C7DC(s32);                         /* extern */
M2C_UNK func_0037D6B8(void *);                      /* extern */
M2C_UNK func_0037D820(void *, s128 *);              /* extern */
s32 func_0037DFD8(void *, s128 *);                  /* extern */
s32 func_0037E060(s32, M2C_UNK *);                  /* extern */
s32 func_0037E28C(s32, s128 *, void *, s128, s128); /* extern */
M2C_UNK func_0037E45C(s128 *, s128 *);              /* extern */
s128 func_0037E7F4(s32);                            /* extern */
M2C_UNK func_0037E820(void *, s32);                 /* extern */
M2C_UNK func_0037EB9C(s32);                         /* extern */
M2C_UNK func_0037F83C(void *);                      /* extern */
s32 func_00381848(void *);                          /* extern */
M2C_UNK func_003818F0(void *);                      /* extern */
M2C_UNK func_003819A4(s32, void *);                 /* extern */
M2C_UNK func_003819E8(s32, void *);                 /* extern */
s32 func_00381A78(void *);                          /* extern */
s32 func_00381A94(void *);                          /* extern */
s32 func_00381AB0(void *);                          /* extern */
M2C_UNK func_00381ACC(void *);                      /* extern */
M2C_UNK func_00381FF0(s32, s32);                    /* extern */
s32 func_0038270C(void *);                          /* extern */
s32 func_00382718();                                /* extern */
M2C_UNK func_003827C4();                            /* extern */
s32 func_00382F0C(s32, void *);                     /* extern */
M2C_UNK func_00383024(s32);                         /* extern */
M2C_UNK func_0038302C(s32);                         /* extern */
M2C_UNK func_003830D4(M2C_UNK **, void **, s128 *); /* extern */
M2C_UNK func_00383210(s128 *);                      /* extern */
s32 func_00383324();                                /* extern */
f32 func_00383384(s32, s32);                        /* extern */
f32 func_00383430(f32, f32);                        /* extern */
M2C_UNK func_00383930(s32, void *);                 /* extern */
M2C_UNK func_003839A0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_00384388(M2C_UNK *, s32, M2C_UNK *);   /* extern */
f32 func_003843F8(s32, M2C_UNK *);                  /* extern */
s32 func_00384444(s32, M2C_UNK *);                  /* extern */
s32 func_00384758(s128);                            /* extern */
M2C_UNK func_00384894(s128, M2C_UNK, f32);          /* extern */
M2C_UNK func_00384CB4(s32, void *);                 /* extern */
s32 func_00384D90();                                /* extern */
M2C_UNK func_00384EF8(s32, void *, void *);         /* extern */
M2C_UNK func_00385368(void *, M2C_UNK);             /* extern */
M2C_UNK func_00385740(M2C_UNK *, s32);              /* extern */
M2C_UNK *func_00385790(M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0038872C(void *, void *);              /* extern */
M2C_UNK func_00388780(s32);                         /* extern */
M2C_UNK func_003887E8(void *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00388858(s32);                             /* extern */
M2C_UNK func_0038A434(s32);                         /* extern */
M2C_UNK func_0038A548(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038A5E8(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_00415D38();                            /* extern */
M2C_UNK func_00416420(M2C_UNK *);                   /* extern */
M2C_UNK func_00416640(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00417228(void *);                      /* extern */
void **func_00417998(M2C_UNK *);                    /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
u32 func_00423B08(f32);                             /* extern */
M2C_UNK func_00426670(s32);                         /* extern */
s32 func_00428C48(M2C_UNK *);                       /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32); /* extern */
s128 func_0044BE04(M2C_UNK);                        /* extern */
s32 func_0044BE58(void *, void *);                  /* extern */
f32 func_0044C39C(M2C_UNK);                         /* extern */
f32 func_0044C3A8(M2C_UNK);                         /* extern */
f32 func_0044C3B8(M2C_UNK);                         /* extern */
s128 func_0044C3C8(s128, f32);                      /* extern */
M2C_UNK func_0044C3DC(M2C_UNK, M2C_UNK);            /* extern */
void *func_0044E280(s32);                           /* extern */
s128 func_00468E24(s128 *, M2C_UNK);                /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_0047DACC(M2C_UNK, M2C_UNK);            /* extern */
void *func_0047DAE4(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_00497B20(void *, s128 *, s128, s128, s128); /* extern */
M2C_UNK func_004EBE68(s32, s32, s32);               /* extern */
M2C_UNK func_005252B0(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00525304(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005CDDF8(void *, void ***);            /* extern */
M2C_UNK func_005DFC38(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005DFC8C(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005E88A4(s32, s32);                    /* extern */
M2C_UNK func_00603860(void *);                      /* extern */
M2C_UNK func_00605748(void *, s32, s128 *);         /* extern */
s32 func_006058FC(void *);                          /* extern */
M2C_UNK func_006059EC(void *);                      /* extern */
s128 func_0060625C(void *, s128 *, s128, s128);     /* extern */
M2C_UNK func_0060630C(void *);                      /* extern */
M2C_UNK func_00606870(void *, s32);                 /* extern */
M2C_UNK func_00607034(void *, s32);                 /* extern */
M2C_UNK func_00607F20(void *);                      /* extern */
M2C_UNK func_006091B4(void *, s32);                 /* extern */
M2C_UNK func_0060A184(void *);                      /* extern */
M2C_UNK func_0060C088(s128 *, void *);              /* extern */
M2C_UNK func_0060CF08(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0060CF68(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0060CFBC(s32, s32);                    /* extern */
M2C_UNK func_0060CFDC(s32, s32);                    /* extern */
M2C_UNK func_0060D114(s32);                         /* extern */
f32 func_0060D260(void *);                          /* extern */
u32 func_0060DFA0(void *, f32);                     /* extern */
M2C_UNK func_0060DFF0(s32, u32);                    /* extern */
M2C_UNK func_0060E57C(s32, f32);                    /* extern */
s32 func_0060EA84(void *);                          /* extern */
M2C_UNK func_00613718(s128 *, void *, f32);         /* extern */
M2C_UNK func_006139A0(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_006139F4(void *);                      /* extern */
M2C_UNK func_0061441C(void *);                      /* extern */
M2C_UNK func_00614A94(void *);                      /* extern */
M2C_UNK func_00614C60(void *);                      /* extern */
f32 func_00616A6C(void *);                          /* extern */
M2C_UNK func_00616ACC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00618FF0(void *);                      /* extern */
M2C_UNK func_0061C6F8(void **, void **);            /* extern */
void **func_00622430(M2C_UNK *);                    /* extern */
s32 func_00622B08(void **, void **);                /* extern */
s8 func_00623398(void *);                           /* extern */
s32 func_006238C8(s32);                             /* extern */
M2C_UNK func_00623918(s32);                         /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00627688(void **, M2C_UNK, s8);        /* extern */
void *malloc(s32);                                  /* extern */
s32 memchr(M2C_UNK *, s8, s32);                     /* extern */
M2C_UNK memmove(void *, s32, s32, s32);             /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, void *, s32); /* extern */
s32 strcmp(M2C_UNK *, M2C_UNK *);                   /* extern */
M2C_UNK strcpy(void *, s32);                        /* extern */
extern s32 D_00635480;
extern f32 D_00635488;
extern M2C_UNK D_00649730;
extern f32 D_00649790;
extern s32 D_0064991C;
extern s32 D_00649D60;
extern s32 D_006981A8;
extern s32 D_006999F0;
extern s32 D_006999FC;
extern s32 D_00699A00;
extern M2C_UNK D_006A2E98;
extern s64 D_006A2F28;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006B6018;
extern M2C_UNK D_006B62F0;
extern M2C_UNK D_006B6360;
extern M2C_UNK D_006B6408;
extern M2C_UNK D_006B6578;
extern M2C_UNK D_006B65E8;
extern M2C_UNK D_006B6830;
extern M2C_UNK D_006B6840;
extern M2C_UNK D_006B6850;
extern M2C_UNK D_006B6908;
extern M2C_UNK D_006B6978;
extern M2C_UNK D_006B6A58;
extern M2C_UNK D_006B6B10;
extern M2C_UNK D_006B6B60;
extern M2C_UNK D_006B6B98;
extern M2C_UNK D_006B6C20;
extern M2C_UNK D_006B6E30;
extern M2C_UNK D_006B6E90;
extern M2C_UNK D_006B7158;
extern M2C_UNK D_006B75F8;
extern M2C_UNK D_006B7828;
extern M2C_UNK D_006B7878;
extern M2C_UNK D_006B78B0;
extern M2C_UNK D_006B7918;
extern M2C_UNK D_0071B060;
extern M2C_UNK D_0071B098;
extern M2C_UNK D_0071B0A8;
extern M2C_UNK D_0071B100;
extern M2C_UNK D_0071B168;
extern M2C_UNK D_0071B180;
extern M2C_UNK D_0071B198;
extern M2C_UNK D_0071B1A8;
extern M2C_UNK D_0071B1C0;
extern M2C_UNK D_0071B1E8;
extern s128 D_0071B200;
extern M2C_UNK D_0071B2B8;
extern M2C_UNK D_0071B2C0;
extern M2C_UNK D_0071B360;
extern M2C_UNK D_0071B4C0;
extern f32 D_0071B4C8;
extern f32 D_0071B4CC;
extern M2C_UNK D_0071B4F8;
extern M2C_UNK D_0071B500;
extern s128 D_0071B530;
extern s128 D_0071B540;
extern s128 D_0071B550;
extern s128 D_0071B560;
extern s128 D_0071B570;
extern s128 D_0071B580;
extern M2C_UNK D_0071B590;
extern M2C_UNK D_0071B5A0;
extern M2C_UNK D_0071B5B0;
extern M2C_UNK D_0071B5C8;
extern M2C_UNK D_0071B5D8;
extern M2C_UNK D_0071B5E8;
extern M2C_UNK D_0071B5F8;
extern M2C_UNK D_0071B608;
extern M2C_UNK D_0071B618;
extern M2C_UNK D_0071B628;
extern M2C_UNK D_0071B630;
extern f32 D_0071B63C;
extern s128 D_0071B6B0;
extern M2C_UNK D_0071B6C0;
extern M2C_UNK D_0071B708;
extern M2C_UNK D_0071B758;
extern M2C_UNK D_0071B778;
extern M2C_UNK D_0071B800;
extern s128 D_0071B8A0;
extern s128 D_0071B8D0;
extern s128 D_0071B900;
extern s128 D_0071B920;
extern M2C_UNK D_0071B950;
extern s128 D_0071B9C0;
extern M2C_UNK D_0071B9D0;
extern M2C_UNK D_0071B9E0;
extern f32 D_0071BA00;
extern f32 D_0071BA04;
extern f32 D_0071BA08;
extern M2C_UNK D_0071BA10;
extern s128 D_0071BA30;
extern M2C_UNK D_0071BA40;
extern M2C_UNK D_0071BA60;
extern M2C_UNK D_0071BA80;
extern f32 D_0071BAA0;
extern f32 D_0071BAA4;
extern f32 D_0071BAAC;
extern M2C_UNK D_0071BB68;
extern s128 D_0071BBC0;
extern f32 D_0071BBD8;
extern f32 D_0071BBE0;
extern f32 D_0071BBE4;
extern f32 D_0071BBE8;
extern f32 D_0071BBEC;
extern M2C_UNK D_0071BC30;
extern M2C_UNK D_0071BC48;
extern M2C_UNK D_0071BC60;
extern M2C_UNK D_0071BC78;
extern f32 D_0071BC8C;
extern f32 D_0071BC90;
extern f32 D_0071BC94;
extern f32 D_0071BCA8;
extern f32 D_0071BCAC;
extern M2C_UNK D_0071BCB0;
extern f32 D_0071BCB8;
extern f32 D_0071BD1C;
extern M2C_UNK D_0071BDA0;
extern s128 D_0071BEB0;
extern s128 D_0071BEE0;
extern s128 D_0071BF10;
extern s128 D_0071BF30;
extern M2C_UNK D_0071BF50;
extern M2C_UNK D_0071BF68;
extern M2C_UNK D_0071BF80;
extern f32 D_0071BF90;
extern M2C_UNK D_0071BF98;
extern f32 D_0071BFB0;
extern f32 D_0071BFB4;
extern M2C_UNK D_0071BFB8;
extern M2C_UNK D_0071BFD0;
extern M2C_UNK D_0071BFE8;
extern M2C_UNK D_0071C000;
extern M2C_UNK D_0071C010;
extern M2C_UNK D_0071C020;
extern M2C_UNK D_0071C030;
extern f32 D_0071C040;
extern f32 D_0071C044;
extern f32 D_0071C048;
extern f32 D_0071C04C;
extern M2C_UNK D_0071C050;
extern M2C_UNK D_0071C070;
extern M2C_UNK D_0071C218;
extern M2C_UNK D_0071C220;
extern M2C_UNK D_0071C230;
extern M2C_UNK D_0071C248;
extern M2C_UNK D_0071C2F0;
extern f32 D_0071C2FC;
extern M2C_UNK D_0071C300;
extern M2C_UNK D_0071C320;
extern M2C_UNK D_0071C340;
extern s128 D_0071C360;
extern M2C_UNK D_0071C370;
extern f32 D_0071C390;
extern f32 D_0071C394;
extern f32 D_0071C398;
extern f32 D_0071C39C;
extern f32 D_0071C3A0;
extern f32 D_0071C3AC;
extern f32 D_0071C410;
extern f32 D_0071C414;
extern M2C_UNK D_0071C420;
extern f32 D_0071C450;
extern f32 D_0071C454;
extern M2C_UNK D_0071C460;
extern M2C_UNK D_0071C480;
extern M2C_UNK D_0071C4A0;
extern M2C_UNK D_0071C4C0;
extern M2C_UNK D_0071C4E0;
extern M2C_UNK D_0071C4F8;
extern M2C_UNK D_0071C508;
extern M2C_UNK D_0071C518;
extern f32 D_0071C528;
extern f32 D_0071C52C;
extern f32 D_0071C530;
extern f32 D_0071C534;
extern f32 D_0071C538;
extern f32 D_0071C53C;
extern f32 D_0071C540;
extern f32 D_0071C544;
extern M2C_UNK D_0071C550;
extern M2C_UNK D_0071C570;
extern f32 D_0071C584;
extern f32 D_0071C588;
extern M2C_UNK D_0071C5B8;
extern f32 D_0071C600;
extern f32 D_0071C604;
extern f32 D_0071C80C;
extern f32 D_0071C8CC;
extern s128 D_0071C8D0;
extern M2C_UNK D_0071C990;
extern M2C_UNK D_0071C9C8;
extern M2C_UNK D_0071C9E0;
extern f32 D_0071C9F4;
extern f32 D_0071C9F8;
extern M2C_UNK D_0071CA50;
extern f32 D_0071CA70;
extern f32 D_0071CA74;
extern f32 D_0071CA78;
extern M2C_UNK D_0071CAB8;
extern f32 D_0071CAC0;
extern f32 D_0071CAC4;
extern f32 D_0071CAC8;
extern f32 D_0071CACC;
extern M2C_UNK D_0071CCC0;
extern M2C_UNK D_0071CCF0;
extern f32 D_0071CCF8;
extern f32 D_0071CCFC;
extern f32 D_0071CD00;
extern f32 D_0071CD04;
extern f32 D_0071CD08;
extern M2C_UNK D_0071CD10;
extern f32 D_0071CD44;
extern f32 D_0071CD48;
extern M2C_UNK D_0071CD50;
extern f32 D_0071CD58;
extern M2C_UNK D_0071D168;
extern s128 D_0071D1F0;
extern M2C_UNK D_0071D220;
extern M2C_UNK D_0071D288;
extern M2C_UNK D_0071D5C8;
extern M2C_UNK D_0071D5F0;
extern M2C_UNK D_0071D9B0;
extern M2C_UNK D_0071D9B8;
extern M2C_UNK D_0071D9C8;
extern s128 D_0071DAB0;
extern M2C_UNK D_0071DC10;
extern M2C_UNK D_0071DDB0;
extern M2C_UNK D_0071DDC0;
extern s128 D_0071DDD0;
extern s128 D_0071DDE0;
extern M2C_UNK D_0071DDF0;
extern s8 D_00728C28;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern M2C_UNK *D_0072D560;
extern M2C_UNK *D_0072D570;
extern M2C_UNK *D_0072D578;
extern s8 D_0072D580;
extern s8 D_0072D588;
extern s8 D_0072D590;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_0061ABA0:
Found jr instruction at _chunk_50996.s line 14364, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0061BA98:
Found jr instruction at _chunk_50996.s line 15332, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

s32 func_00606A7C(s32 arg0, void *arg1) {
    f32 temp_f0;
    s32 var_v0;
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg1, void **, 0xC0);
    if (temp_t5 != NULL) {
        if (M2C_FIELD(temp_t5, u8 *, 4) == 1) {
            temp_f0 = M2C_FIELD(arg1, f32 *, 0xCC) - D_00635488;
            M2C_FIELD(arg1, f32 *, 0xCC) = temp_f0;
            if (temp_f0 < 0.0f) {
                M2C_FIELD(arg1, f32 *, 0xCC) = 0.0f;
                return 1;
            }
            return 0;
        }
        goto block_5;
    }
block_5:
    var_v0 = 0;
    if (temp_t5 != NULL) {
        var_v0 = M2C_FIELD(temp_t5, u8 *, 4) == 1;
    }
    return var_v0;
}
