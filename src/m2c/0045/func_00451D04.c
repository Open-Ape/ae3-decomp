#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 __fixunsdfdi(s32, s32);                         /* extern */
s32 dpcmp(s32);                                     /* extern */
s32 dpsub(s32, s32);                                /* extern */
s128 *fptodp(f32);                                  /* extern */
M2C_UNK func_00103AB0(s128 *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00103CE8(M2C_UNK **);                  /* extern */
s32 func_00103E60(s128 *, s128 *, M2C_UNK *);       /* extern */
M2C_UNK func_00103F8C(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001043E8(s128 *, s32, M2C_UNK);        /* extern */
M2C_UNK func_00104434(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_00104448(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_00104470(s128 *, M2C_UNK);             /* extern */
f32 func_001044B8(s128 *, M2C_UNK);                 /* extern */
s32 func_001044D0(s128 *, s32);                     /* extern */
f32 func_001051C0(s32, s32, s128 *, s32, s128 *, s32); /* extern */
M2C_UNK func_00105300(s128 *);                      /* extern */
M2C_UNK func_00105378(s128 *);                      /* extern */
M2C_UNK func_00105710(s128 *, s32, M2C_UNK *);      /* extern */
s32 func_00105C74(s32, M2C_UNK, s64);               /* extern */
M2C_UNK func_00105E98(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_00105FD4(M2C_UNK);                     /* extern */
s128 func_001063BC(s128);                           /* extern */
M2C_UNK func_0010647C(s128 *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00106E84(s128, M2C_UNK);               /* extern */
M2C_UNK func_001072A4(s128 *, M2C_UNK *);           /* extern */
s32 func_00107898(s128 *, M2C_UNK *);               /* extern */
M2C_UNK func_00107D28(s32, M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_00107E28(s32, M2C_UNK);                /* extern */
M2C_UNK func_00107FC0(s32);                         /* extern */
M2C_UNK func_001081A8(s128 *, s128 *, void *);      /* extern */
M2C_UNK func_00108710(M2C_UNK, s128 *);             /* extern */
s128 func_00108830();                               /* extern */
M2C_UNK func_00108990(M2C_UNK *, f32);              /* extern */
s32 func_00108AB8();                                /* extern */
M2C_UNK func_00108EB0(s128 *);                      /* extern */
M2C_UNK func_0010A24C(s128 *, M2C_UNK *, M2C_UNK, f32); /* extern */
M2C_UNK func_0010A360(void *);                      /* extern */
M2C_UNK func_0010A6C8(void *);                      /* extern */
M2C_UNK func_0010A7A4(s128 *);                      /* extern */
M2C_UNK func_0010A7FC(s128 *, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0010A86C(void *);                      /* extern */
M2C_UNK func_0010A9F8(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0010AA48(s32);                         /* extern */
M2C_UNK func_0010AA90(s32, s128 *, s128 *);         /* extern */
f32 func_0010B0D4(M2C_UNK, M2C_UNK);                /* extern */
s32 func_0010B1AC();                                /* extern */
M2C_UNK func_0010B1F0(M2C_UNK);                     /* extern */
M2C_UNK func_0010B234(s128 *);                      /* extern */
M2C_UNK func_0010B334(void *);                      /* extern */
s32 func_0010BC3C();                                /* extern */
M2C_UNK func_0010BCD0();                            /* extern */
M2C_UNK func_0010C83C(void *);                      /* extern */
M2C_UNK func_0010CD14(s128 *);                      /* extern */
M2C_UNK func_0010CD64(s128 *, f32);                 /* extern */
M2C_UNK func_0010CD9C(s128 *);                      /* extern */
M2C_UNK func_0010CE28(M2C_UNK **);                  /* extern */
M2C_UNK func_0010D040(s128 *);                      /* extern */
M2C_UNK func_0010D080(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0010D098(s128 *, f32);                 /* extern */
M2C_UNK func_0010D13C(s128 *, s128 *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_0010D1AC(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_0010D3DC(s128 *);                      /* extern */
M2C_UNK func_0010D530(s128 *);                      /* extern */
M2C_UNK func_0010D608(M2C_UNK **);                  /* extern */
M2C_UNK func_0010D6D4(s128 *, s128 *, s128 *, M2C_UNK); /* extern */
M2C_UNK func_0010DB3C(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0010DB50(M2C_UNK *);                   /* extern */
M2C_UNK func_0010E4CC(s128 *, s128 *, s128 *, M2C_UNK *); /* extern */
M2C_UNK func_0010E794(s128 *);                      /* extern */
M2C_UNK func_0010EFE0(s128 *, s128 *);              /* extern */
M2C_UNK func_0010F074(void *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_0010F778(void *, M2C_UNK *);               /* extern */
M2C_UNK func_0010F7A8(s128 *, M2C_UNK, f32);        /* extern */
s32 func_0010F818(s32, s32);                        /* extern */
M2C_UNK *func_0010F834(s32, s32);                   /* extern */
s32 func_0010F894(s128 *, s32);                     /* extern */
M2C_UNK func_00110334();                            /* extern */
M2C_UNK func_00111B14();                            /* extern */
M2C_UNK func_00112270();                            /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0015C19C(s32, M2C_UNK);                /* extern */
s32 func_0015C1E8();                                /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK *, M2C_UNK **, s128 *, s128, s128, s32, s128, s128, s128, s128, s128); /* extern */
M2C_UNK func_0015DF6C(s32, s128 *);                 /* extern */
M2C_UNK func_0015E104(s128 *, s128, s128);          /* extern */
s32 func_001651E4(s128 *);                          /* extern */
s32 func_001652A8(s128);                            /* extern */
M2C_UNK func_00165494(s16 *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00165578(void *, s128 *, s128);        /* extern */
s32 func_001815AC();                                /* extern */
void *func_001C07A8(s128 *, s32);                   /* extern */
s32 func_001C0810();                                /* extern */
void *func_001C12D0(s128 *, s32);                   /* extern */
s32 func_001C1338();                                /* extern */
M2C_UNK func_001CEBC4(s128 *, void *);              /* extern */
s32 func_001CEC08(s128, s128);                      /* extern */
void *func_001D4330(s128 *, s128 *);                /* extern */
s32 func_001D4374();                                /* extern */
M2C_UNK func_00207F90(s128 *);                      /* extern */
M2C_UNK func_002082CC(s128 *, s128 *);              /* extern */
M2C_UNK func_00208470(M2C_UNK);                     /* extern */
M2C_UNK func_0020AD90(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0020AE70(M2C_UNK *, M2C_UNK, s32);     /* extern */
M2C_UNK func_0020AF68(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0020B0C4(s32);                         /* extern */
void *func_0020B130(s128 *, s128, s128, s128);      /* extern */
M2C_UNK func_0020B350(void *, void *);              /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_0020B628();                            /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, f32);          /* extern */
M2C_UNK func_0020D244(s128, s128, f32, f32);        /* extern */
void *func_00221644();                              /* extern */
s32 func_00221668(s32);                             /* extern */
M2C_UNK func_00238F04(s128 *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00239290(s128 *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00239324(s128 *, M2C_UNK *, s128, M2C_UNK); /* extern */
M2C_UNK func_00239624(s32);                         /* extern */
M2C_UNK func_00239630(void *);                      /* extern */
M2C_UNK func_0023F9A0(M2C_UNK **);                  /* extern */
M2C_UNK func_002460A0(s32, void *);                 /* extern */
s32 func_002460BC();                                /* extern */
M2C_UNK func_002464B0(void *, s32, f32, f32);       /* extern */
M2C_UNK func_00246604(void *);                      /* extern */
s128 *func_00246F88(M2C_UNK *, s32);                /* extern */
M2C_UNK func_00253FBC(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_00254094(s32, f32);                    /* extern */
M2C_UNK func_002540E4(s32, s128, s128, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00254280(s32);                         /* extern */
M2C_UNK func_00267F8C(s32, s128 *, s128, s128, s128); /* extern */
s32 func_002689F8(s32);                             /* extern */
s32 func_00268A50(s32);                             /* extern */
M2C_UNK func_0026AF54(s32, f32);                    /* extern */
M2C_UNK func_0026AF80(s32, u8);                     /* extern */
s32 func_0026CC60();                                /* extern */
M2C_UNK func_0026CCF0(f32);                         /* extern */
M2C_UNK func_0026CD6C(f32);                         /* extern */
M2C_UNK func_0027242C(s32, s32);                    /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_00275DD8(s128 *, s128 *);              /* extern */
M2C_UNK func_00275E64(s128 *, s128 *);              /* extern */
M2C_UNK func_00275F78(s32, s128 *);                 /* extern */
M2C_UNK func_00276234(s128 *, s128 *);              /* extern */
M2C_UNK func_002762BC(s32, M2C_UNK);                /* extern */
M2C_UNK func_00276538(s128 *, s128);                /* extern */
M2C_UNK func_002773BC(s128 *);                      /* extern */
f32 func_002773D4(s128 *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_002782D0(s128 *);                      /* extern */
s32 func_0027F8CC(s32, void *, s128 *, M2C_UNK);    /* extern */
s128 *func_00281870();                              /* extern */
s32 func_0028197C(s128 *, s128 *);                  /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
void func_002855C4(void *, s128, s128, void *, u8);   /* extern */
M2C_UNK func_0028565C(s32 *, M2C_UNK, s128, M2C_UNK, f32); /* extern */
M2C_UNK func_0028572C(M2C_UNK, s128, s128 *, M2C_UNK, s128, s128, s128, s128); /* extern */
void *func_00285D64(s32, s32);                      /* extern */
M2C_UNK func_00285E60(void *, f32, f32, s128, s128, s128); /* extern */
M2C_UNK func_0028FFB0(s128 *, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_0029023C(void *, s128, s128, M2C_UNK); /* extern */
M2C_UNK func_00359D08();                            /* extern */
M2C_UNK func_0035AB88(s128 *, s128 *);              /* extern */
M2C_UNK func_0036252C(s128 *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00364890(s128 *);                      /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
s128 *func_0041B800(M2C_UNK);                       /* extern */
u64 func_00422D30(u64, u64);               /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_00441308(s32);                             /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128, s128);    /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
M2C_UNK func_00442274(s128 *);                      /* extern */
M2C_UNK func_004432CC(s128 *);                      /* extern */
M2C_UNK func_00443348(void *);                      /* extern */
void **func_00443A30(void *);                       /* extern */
s128 func_0044BD3C(f32, f32, f32, f32, s128, s128); /* extern */
s128 func_0044BD80(s128, s32, f32, void *, s32, s32, s32); /* extern */
M2C_UNK func_0044BDCC(s128 **, s128 *, M2C_UNK);    /* extern */
s32 func_0044BE58(void *, void *);                  /* extern */
M2C_UNK func_0044BE94(s32 *);                       /* extern */
M2C_UNK func_0044BF30(s128 *);                      /* extern */
M2C_UNK func_0044C36C(void *, void **, f32);        /* extern */
s128 func_0044C3C8(M2C_UNK, f32);                   /* extern */
M2C_UNK func_0044E654(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0044E6BC(void *, M2C_UNK);             /* extern */
M2C_UNK func_0044F1C8(M2C_UNK *);                   /* extern */
M2C_UNK func_0044F364(M2C_UNK *);                   /* extern */
M2C_UNK func_0044F434(M2C_UNK *);                   /* extern */
M2C_UNK func_0044F610(M2C_UNK *);                   /* extern */
M2C_UNK func_0044F72C(M2C_UNK *);                   /* extern */
s32 func_00450C48(void *);                          /* extern */
s32 func_00450C98();                                /* extern */
s32 func_00451C14(void *);                          /* extern */
M2C_UNK func_00457008();                            /* extern */
M2C_UNK func_00458580(M2C_UNK *, M2C_UNK);          /* extern */
void *func_004585E0(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_0045B04C(s128 *);                      /* extern */
M2C_UNK func_0045B8D4(s128 *);                      /* extern */
M2C_UNK func_0045CEAC(void *, f32);                 /* extern */
M2C_UNK func_0045EE14(void *, s32);                 /* extern */
M2C_UNK func_0045EF84(void *);                      /* extern */
M2C_UNK func_0045F054(void *);                      /* extern */
M2C_UNK func_0045F1BC(void *);                      /* extern */
M2C_UNK func_0046090C(void *);                      /* extern */
M2C_UNK func_0046099C(void *);                      /* extern */
M2C_UNK func_00462108(void *);                      /* extern */
M2C_UNK func_00462110(s128 *);                      /* extern */
M2C_UNK func_00462118(s32, s128 *);                 /* extern */
M2C_UNK func_00462128(s32, s32, s32);               /* extern */
M2C_UNK func_004621BC(s32, void *);                 /* extern */
M2C_UNK func_004621CC(s32, s128 *, M2C_UNK);        /* extern */
s32 func_00462200(s128 *, s128 *, void *, M2C_UNK); /* extern */
M2C_UNK func_004624BC(s128 *);                      /* extern */
s32 iStartTimerCounter(s32);                        /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s128 *, s128 *); /* extern */
M2C_UNK strcpy(void *, M2C_UNK *);                  /* extern */
s32 func_0044BE04(M2C_UNK);                         /* static */
void func_0045AD78(s128 *arg0, s128 *arg1, M2C_UNK *arg2); /* static */
void func_0045F0BC(void *arg0);                     /* static */
void func_00460954(void *arg0);                     /* static */
extern M2C_UNK D_0062FA80;
extern M2C_UNK D_0062FB10;
extern M2C_UNK D_006302B8;
extern s32 D_006302D4;
extern M2C_UNK D_006303E8;
extern M2C_UNK D_006304B8;
extern M2C_UNK D_00630518;
extern u8 D_006305D8;
extern M2C_UNK D_006308D8;
extern f32 D_00635488;
extern u8 D_00635548;
extern s32 D_00649D60;
extern M2C_UNK D_00698E48;
extern s32 D_006A2E28;
extern s64 D_006A2F28;
extern M2C_UNK D_006A2F38;
extern M2C_UNK D_006A3100;
extern M2C_UNK D_006A31C0;
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A3298;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A32C0;
extern M2C_UNK D_006A3348;
extern M2C_UNK D_006A34A0;
extern M2C_UNK D_006A34F0;
extern M2C_UNK D_006A3578;
extern M2C_UNK *D_006A3608;
extern M2C_UNK D_006A3698;
extern M2C_UNK *D_006A3788;
extern M2C_UNK *D_006A37B8;
extern M2C_UNK *D_006A37E8;
extern M2C_UNK *D_006A3818;
extern M2C_UNK D_006A3848;
extern M2C_UNK *D_006A3878;
extern M2C_UNK D_006A38A8;
extern M2C_UNK *D_006A38D8;
extern M2C_UNK *D_006A3908;
extern M2C_UNK *D_006A3938;
extern M2C_UNK *D_006A3968;
extern M2C_UNK *D_006A3998;
extern M2C_UNK *D_006A39C8;
extern M2C_UNK *D_006A39F8;
extern M2C_UNK *D_006A3A28;
extern M2C_UNK D_006A3A58;
extern M2C_UNK D_006A3AE8;
extern M2C_UNK D_006A3B18;
extern M2C_UNK D_006A3C78;
extern M2C_UNK D_006A3E10;
extern M2C_UNK D_006A3E58;
extern M2C_UNK D_006A3EC8;
extern M2C_UNK D_006A3F00;
extern M2C_UNK D_006A3F68;
extern M2C_UNK D_006A3FC8;
extern M2C_UNK D_006A4030;
extern M2C_UNK D_006A40C0;
extern M2C_UNK D_006A4108;
extern M2C_UNK D_006A4150;
extern M2C_UNK D_006A4160;
extern M2C_UNK D_006A4170;
extern M2C_UNK D_006A4180;
extern M2C_UNK D_006A4190;
extern M2C_UNK D_006A4220;
extern M2C_UNK D_006A4280;
extern M2C_UNK D_006A42C0;
extern M2C_UNK D_006A44A8;
extern M2C_UNK D_006A44F0;
extern s128 D_006B81A0;
extern M2C_UNK D_006B8228;
extern s128 D_006B83F8;
extern s128 D_006B8408;
extern M2C_UNK D_006B8428;
extern M2C_UNK D_006B8450;
extern s128 D_006B8B70;
extern M2C_UNK D_006B8B80;
extern s128 D_006B8BA0;
extern s128 D_006B8BD8;
extern s128 D_006B8C20;
extern M2C_UNK D_006B8C50;
extern s128 D_006B8C70;
extern M2C_UNK D_006B8C78;
extern s128 D_006B8C88;
extern s128 D_006B8C98;
extern s128 D_006B8CA8;
extern s128 D_006B8CB8;
extern s128 D_006B8CC8;
extern s128 D_006B8CD8;
extern s128 D_006B8CE8;
extern s128 D_006B8CF8;
extern s128 D_006B8D10;
extern s128 D_006B8D20;
extern s128 D_006B8D38;
extern M2C_UNK D_006B8D50;
extern f32 D_006B8D58;
extern s128 D_006B8DE8;
extern f32 D_006B8DF0;
extern f32 D_006B8DF4;
extern f32 D_006B8DF8;
extern f32 D_006B8F90;
extern f32 D_006B8F94;
extern f32 D_006B8F98;
extern s128 D_006B90E0;
extern s128 D_006B90F0;
extern f32 D_006B9100;
extern f32 D_006B9104;
extern f32 D_006B9108;
extern f32 D_006B910C;
extern M2C_UNK D_006B91D0;
extern M2C_UNK D_006B91E0;
extern M2C_UNK D_006B9200;
extern s128 D_006B9220;
extern f32 D_006B950C;
extern f32 D_006B9510;
extern f32 D_006B9514;
extern f32 D_006B9518;
extern f32 D_006B951C;
extern f32 D_006B9524;
extern f32 D_006B9528;
extern f32 D_006B952C;
extern f32 D_006B9530;
extern s128 D_006B9558;
extern f32 D_006B9588;
extern f32 D_006B9594;
extern f32 D_006B9598;
extern f32 D_006B959C;
extern f32 D_006B95A0;
extern f32 D_006B95A4;
extern f32 D_006B95A8;
extern f32 D_006B9640;
extern f32 D_006B9644;
extern M2C_UNK D_006B96D0;
extern f32 D_006B96E0;
extern f32 D_006B96E4;
extern f32 D_006B9714;
extern f32 D_006B9718;
extern f32 D_006B971C;
extern f32 D_006B9720;
extern f32 D_006B9724;
extern f32 D_006B972C;
extern f32 D_006B9730;
extern f32 D_006B9734;
extern f32 D_006B9738;
extern M2C_UNK D_006B9800;
extern f32 D_006B981C;
extern f32 D_006B9820;
extern f32 D_006B9F60;
extern f32 D_006B9F64;
extern M2C_UNK D_006BA018;
extern M2C_UNK *D_006BA168;
extern M2C_UNK D_006BA170;
extern M2C_UNK D_006BA178;
extern M2C_UNK D_006BA198;
extern M2C_UNK D_006BA1B8;
extern M2C_UNK D_006BA1D0;
extern M2C_UNK D_006BA1F0;
extern M2C_UNK D_006BA260;
extern M2C_UNK D_006BA268;
extern M2C_UNK D_006BA278;
extern s128 D_006BA290;
extern s128 D_006BA2A0;
extern M2C_UNK D_006BA2A8;
extern M2C_UNK D_006BA2B0;
extern M2C_UNK D_006BA2B8;
extern f32 D_006BA318;
extern M2C_UNK D_006BA370;
extern M2C_UNK D_006BA388;
extern M2C_UNK D_006BA3A8;
extern M2C_UNK D_006BA3C8;
extern f32 D_006BA6D8;
extern M2C_UNK D_006BA858;
extern M2C_UNK D_006BA8E8;
extern s128 D_006BA938;
extern M2C_UNK D_006BA9A8;
extern M2C_UNK D_006BAC20;
extern M2C_UNK D_006BADA0;
extern s128 D_006BADB0;
extern s128 D_006BADC8;
extern M2C_UNK D_006BADE0;
extern f32 D_006BADF4;
extern f32 D_006BADF8;
extern M2C_UNK D_006BAF78;
extern M2C_UNK D_006BB038;
extern M2C_UNK D_006BB048;
extern f32 D_006BB050;
extern f32 D_006BB054;
extern f32 D_006BB0B4;
extern M2C_UNK D_006BB560;
extern M2C_UNK D_006BB5C0;
extern M2C_UNK D_006BB5D8;
extern M2C_UNK D_006BB5F0;
extern s128 D_006BB680;
extern s128 D_006BB688;
extern s128 D_006BB690;
extern s128 D_006BB6D0;
extern M2C_UNK D_006BB7A0;
extern M2C_UNK D_006BB7B8;
extern M2C_UNK D_006BB7C0;
extern s128 D_006BB7D0;
extern f32 D_006BB7D8;
extern f32 D_006BB7DC;
extern M2C_UNK D_006BB808;
extern M2C_UNK D_006BB818;
extern M2C_UNK D_006BB828;
extern M2C_UNK D_006BB838;
extern M2C_UNK D_006BB868;
extern s128 D_006BB878;
extern s128 D_006BB880;
extern M2C_UNK D_006BB890;
extern M2C_UNK D_006BB8A0;
extern M2C_UNK D_006BB8B0;
extern M2C_UNK D_006BB8C0;
extern s128 D_006BB8D0;
extern s128 D_006BB8E0;
extern M2C_UNK D_006BB8F0;
extern M2C_UNK D_006BB900;
extern M2C_UNK D_006BB910;
extern M2C_UNK D_006BB920;
extern s128 D_006BB930;
extern f32 D_006BB944;
extern f32 D_006BB948;
extern f32 D_006BB94C;
extern f32 D_006BB950;
extern f32 D_006BB9C4;
extern f32 D_006BB9C8;
extern f32 D_006BB9CC;
extern f32 D_006BB9D0;
extern f32 D_006BB9D4;
extern s128 D_006BBBB0;
extern M2C_UNK D_006BBBC0;
extern M2C_UNK D_006BBBD8;
extern M2C_UNK D_006BBBF0;
extern s128 D_006BBC00;
extern f32 D_006BBC10;
extern f32 D_006BBC14;
extern s128 D_006BC460;
extern s128 D_006BC470;
extern s128 D_006BC480;
extern s128 D_006BC490;
extern f32 D_006BC4A0;
extern f32 D_006BC4A4;
extern f32 D_006BC5A8;
extern f32 D_006BC5AC;
extern f32 D_006BC5B0;
extern f32 D_006BC5B4;
extern f32 D_006BC5B8;
extern f32 D_006BC5BC;
extern f32 D_006BC5C0;
extern M2C_UNK D_006BC618;
extern f32 D_006BC620;
extern f32 D_006BC624;
extern f32 D_006BC628;
extern f32 D_006BC62C;
extern f32 D_006BC630;
extern s128 D_006BC698;
extern s128 D_006BC6A8;
extern f32 D_006BC6B8;
extern f32 D_006BC6BC;
extern f32 D_006BC6C0;
extern M2C_UNK D_006BC7F0;
extern s128 D_006BC800;
extern M2C_UNK D_006BC808;
extern M2C_UNK D_006BC818;
extern f32 D_006BC8B0;
extern f32 D_006BC8B4;
extern f32 D_006BC9A0;
extern f32 D_006BC9A4;
extern f32 D_006BC9A8;
extern f32 D_006BC9AC;
extern f32 D_006BC9B8;
extern f32 D_006BC9C0;
extern M2C_UNK D_006BC9D0;
extern f32 D_006BC9F4;
extern f32 D_006BC9F8;
extern f32 D_006BC9FC;
extern M2C_UNK D_006BD2C0;
extern M2C_UNK D_006BD2E0;
extern M2C_UNK D_006BD2E8;
extern M2C_UNK D_006BD2F8;
extern M2C_UNK D_006BD300;
extern u8 D_0072C6D8;
extern s128 D_0072DD10;
extern M2C_UNK D_00770E80;
extern M2C_UNK *D_00771280;
/*
Decompilation failure in function func_00444B3C:
Found jr instruction at _chunk_177057.s line 1060, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_004459D4:
Found jr instruction at _chunk_177057.s line 1460, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0044647C:
Found jr instruction at _chunk_177057.s line 1748, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00446BE4:
Found jr instruction at _chunk_177057.s line 1965, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00447240:
Found jr instruction at _chunk_177057.s line 2205, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00447870:
Found jr instruction at _chunk_177057.s line 2395, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00457734:
Found jr instruction at _chunk_177057.s line 7332, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0045C98C:
Found jr instruction at _chunk_177057.s line 9589, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


s128 *func_00451D04(void *arg0)
{
  u8 sp[0x10];
  void *var_s0;
  var_s0 = arg0;
  arg0 = func_0041B800(0x14);
  func_0020B350(sp, var_s0 + 8);
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) (*((s32 *) (((s8 *) var_s0) + 4)));
  var_s0 = *((void **) (((s8 *) var_s0) + 0x10));
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006A3B18;
  func_0020B350(arg0 + 8, sp);
  *((void **) (((s8 *) arg0) + 0x10)) = var_s0;
  func_0020B3B8(sp);
  return arg0;
}
