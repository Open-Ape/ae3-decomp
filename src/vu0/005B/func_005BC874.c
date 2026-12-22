#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
/* matching device: -mvu0-use-vf1-vf31 (the flags of this folder) for the vector arithmetic of this version. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* The result of the segment test: the point and, at 0x2C, whether anything was hit. */
typedef struct {
    s128 point;
    u8 pad10[0x1C];
    u8 hit;
} SegmentHit;

typedef struct {
    u8 pad0[0x30C];
    s32 field30C;
    u8 pad310[0x80];
    s128 pos;
    u8 pad3A0[0x60];
    s128 origin;
    u8 pad410[0x60];
    u8 field470;
    u8 pad471[0xF];
    s128 safe;
} Walker;

void func_0029023C(SegmentHit *, s128, s128, s32, s32, s32);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);

static inline s128 add(s128 a, s128 b) {
    Vec sum;
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, sum);
}

static inline s128 subtract(s128 a, s128 b) {
    Vec difference;
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, difference);
}

/* Lifts the position until the way to it from the origin is free, then puts it back on the ground. */
void func_005BC874(Walker *self) {
    if (self->field30C != 0 && self->field470 != 0) {
        s128 pos = self->pos;
        s32 count = 0;
        SegmentHit result;
        for (;;) {
            s128 step = m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f);
            func_0029023C(&result, add(self->origin, step), pos, 0, 0, 0);
            if (!result.hit || count >= 100) {
                break;
            }
            ++count;
            pos = add(pos, step);
        }
        func_001E0D74(func_003704E8(func_001E11E8("trap")), "failsafe:%d\n", count);
        if (count > 0) {
            func_0029023C(&result, pos, subtract(pos, m2c_ee_vec4_bits(0.0f, 30.0f, 0.0f, 0.0f)), 0, 0, 0);
            if (result.hit) {
                pos = result.point;
            }
        }
        self->safe = pos;
    }
}
#else
s64 fptodp(f32);                                    /* extern */
s32 func_001651E4();                       /* extern */
void *func_001652A8();                     /* extern */
s32 func_00165578();         /* extern */
M2C_UNK func_00168838();                    /* extern */
M2C_UNK func_001E0D74(); /* extern */
s32 func_001E11E8();                       /* extern */
s32 func_00207574();                          /* extern */
M2C_UNK func_00207650(); /* extern */
M2C_UNK func_00208CE8();                 /* extern */
s32 func_00208F2C();                          /* extern */
M2C_UNK func_0020AE70();  /* extern */
s32 func_0020AF68();                          /* extern */
void **func_0020B150();                          /* extern */
M2C_UNK func_0020B498();          /* extern */
M2C_UNK func_0020BC3C();           /* extern */
M2C_UNK func_0020BD78(); /* extern */
M2C_UNK func_0020C0F8();          /* extern */
M2C_UNK func_002215E0();     /* extern */
void **func_00221644();                             /* extern */
s32 func_00221668();                          /* extern */
s32 func_002216C0();                          /* extern */
M2C_UNK func_0023C3D8();                 /* extern */
M2C_UNK func_0023C898();                    /* extern */
f32 func_0023CAE8();                    /* extern */
s32 func_0023F4A0();                                /* extern */
M2C_UNK func_0023F6C4();         /* extern */
s32 func_002410F8();                                /* extern */
M2C_UNK func_00241200();         /* extern */
s32 func_002460BC();                                /* extern */
M2C_UNK func_002464B0();       /* extern */
M2C_UNK func_002464D0();                      /* extern */
M2C_UNK func_002478EC();                   /* extern */
M2C_UNK func_00247A9C(); /* extern */
M2C_UNK func_00247FC8();  /* extern */
s32 func_00253074();                                /* extern */
s32 func_00253260();                     /* extern */
s8 func_00254304();                /* extern */
s32 func_00256444();                     /* extern */
M2C_UNK func_00256490();            /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                     /* extern */
M2C_UNK func_0025F5DC();               /* extern */
M2C_UNK func_00267F8C(); /* extern */
s32 func_00268AA4();                             /* extern */
M2C_UNK func_0026B310();              /* extern */
M2C_UNK func_0026B3A4();                /* extern */
M2C_UNK func_0026B5B4();        /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271764();                                /* extern */
void *func_0027240C();                   /* extern */
M2C_UNK func_002799B8();               /* extern */
void *func_0027F8CC();  /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();          /* extern */
s32 func_0028197C();         /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
M2C_UNK func_0028572C(); /* extern */
M2C_UNK func_00285EEC();     /* extern */
M2C_UNK func_0028FA34(); /* extern */
M2C_UNK func_0029023C(); /* extern */
s32 func_002BFE18();                         /* extern */
s32 func_003216BC();                                /* extern */
s32 func_0032D214();                                /* extern */
s32 func_00359D08();                                /* extern */
void *func_00359E74();               /* extern */
M2C_UNK func_0035A17C();                      /* extern */
M2C_UNK func_0035AB88();  /* extern */
M2C_UNK func_0036252C(); /* extern */
f32 func_0036DA14();     /* extern */
f32 func_0036DBF4();                             /* extern */
f32 func_0036F4D4();                       /* extern */
s32 func_0036F508();     /* extern */
s32 func_003704E8();                             /* extern */
s32 func_003713F8();                     /* extern */
M2C_UNK func_00371424();        /* extern */
s32 func_00371DE4();                             /* extern */
M2C_UNK func_00371EC0();                      /* extern */
M2C_UNK func_00371F0C();                   /* extern */
s128 func_00371F50();                               /* extern */
f32 func_00372090();                        /* extern */
f32 func_00372254();                        /* extern */
M2C_UNK func_00372300();                         /* extern */
s32 func_003723B0();                          /* extern */
M2C_UNK func_003723D8();                         /* extern */
M2C_UNK func_00372418();                         /* extern */
M2C_UNK func_003724A0();                      /* extern */
M2C_UNK func_003724E4();                      /* extern */
f32 func_003729CC();                        /* extern */
s32 func_00373AE4();                        /* extern */
M2C_UNK func_00373C18(); /* extern */
M2C_UNK func_00373D30();                    /* extern */
M2C_UNK func_0037494C(); /* extern */
M2C_UNK func_00375E28();              /* extern */
M2C_UNK func_00375FA4();                      /* extern */
M2C_UNK func_00376088();                      /* extern */
M2C_UNK func_00377E50();     /* extern */
M2C_UNK func_00377EE8();                         /* extern */
M2C_UNK func_00377EF0();              /* extern */
M2C_UNK func_00377FA4();                      /* extern */
M2C_UNK func_00378100();            /* extern */
M2C_UNK func_003781D0();            /* extern */
M2C_UNK func_003785C8();                         /* extern */
M2C_UNK func_00378640();                         /* extern */
M2C_UNK func_00378820();          /* extern */
M2C_UNK func_00378AEC();            /* extern */
M2C_UNK func_00378B88();                    /* extern */
M2C_UNK func_00378BD4();                      /* extern */
M2C_UNK func_00378C50();                    /* extern */
M2C_UNK func_00378D08();                      /* extern */
M2C_UNK func_00378D5C();                         /* extern */
M2C_UNK func_00378DD4();                      /* extern */
M2C_UNK func_00379044();            /* extern */
M2C_UNK func_00379150();   /* extern */
M2C_UNK func_003794F8();          /* extern */
M2C_UNK func_00379864();                      /* extern */
M2C_UNK func_00379B9C();     /* extern */
M2C_UNK func_00379EF8();    /* extern */
s128 *func_0037A0B8();                        /* extern */
s128 *func_0037A1CC(); /* extern */
M2C_UNK func_0037A450();            /* extern */
M2C_UNK func_0037A538();              /* extern */
M2C_UNK func_0037A598(); /* extern */
s32 func_0037A6A8();                   /* extern */
M2C_UNK func_0037A6DC(); /* extern */
f32 func_0037A6E4();                        /* extern */
M2C_UNK func_0037A6EC();               /* extern */
M2C_UNK func_0037A738();               /* extern */
f32 func_0037A75C();      /* extern */
s32 func_0037A7AC();                                /* extern */
M2C_UNK func_0037A7D0();          /* extern */
M2C_UNK func_0037A84C(); /* extern */
s32 func_0037A8AC();                         /* extern */
s32 func_0037A8D0();                         /* extern */
s128 func_0037A948();                               /* extern */
s8 func_0037AB94();               /* extern */
M2C_UNK func_0037ACFC();                            /* extern */
M2C_UNK func_0037B540();              /* extern */
f32 func_0037B960();                  /* extern */
s32 func_0037BA5C();              /* extern */
s8 func_0037BBAC();                        /* extern */
M2C_UNK func_0037BDC8(); /* extern */
M2C_UNK func_0037BF20(); /* extern */
M2C_UNK func_0037C0D8();                   /* extern */
M2C_UNK func_0037C27C();                      /* extern */
M2C_UNK func_0037C384();                      /* extern */
M2C_UNK func_0037C8B4();                 /* extern */
void **func_0037D348();                             /* extern */
M2C_UNK func_0037D5C0();                      /* extern */
M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_0037D820();              /* extern */
s32 func_0037DFD8();      /* extern */
s32 func_0037E060();               /* extern */
s32 func_0037E28C();          /* extern */
M2C_UNK func_0037F978();         /* extern */
s128 *func_0037FEF8();            /* extern */
void *func_0037FF04();                           /* extern */
void *func_0037FF10();                           /* extern */
M2C_UNK func_00380024();               /* extern */
M2C_UNK func_003809E8(); /* extern */
M2C_UNK func_00381320();                    /* extern */
M2C_UNK func_00381CCC();              /* extern */
M2C_UNK func_00381D38();                      /* extern */
M2C_UNK func_00383BEC();                         /* extern */
M2C_UNK func_00383E00();          /* extern */
M2C_UNK func_0038417C();                         /* extern */
M2C_UNK func_0038424C();   /* extern */
M2C_UNK func_003842F8();                    /* extern */
f32 func_003843F8();                  /* extern */
M2C_UNK func_003851B8();            /* extern */
M2C_UNK func_00385258();                    /* extern */
s128 *func_003A5AB8();                              /* extern */
s128 *func_003A5AC4();                              /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
void ***func_0041B800();         /* extern */
M2C_UNK func_00441F40();              /* extern */
M2C_UNK func_00441F70();      /* extern */
M2C_UNK func_004432CC();                      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32); /* extern */
s128 func_0044BD80();             /* extern */
M2C_UNK func_0044BE04();                        /* extern */
s32 func_0044BE58();                  /* extern */
M2C_UNK func_0044BE94();                      /* extern */
f32 func_0044C39C();                            /* extern */
f32 func_0044C3A8();                            /* extern */
f32 func_0044C3B8();                            /* extern */
s128 func_0044C3C8();                   /* extern */
M2C_UNK func_0044C3DC();            /* extern */
M2C_UNK func_00462E90();                 /* extern */
M2C_UNK func_00463258();           /* extern */
M2C_UNK func_0046328C();                    /* extern */
s32 func_00468E24();                 /* extern */
f32 func_004748AC();                   /* extern */
M2C_UNK func_005BF998();                      /* extern */
M2C_UNK func_005BF9AC();             /* extern */
M2C_UNK func_005BFBD8();                      /* extern */
M2C_UNK func_005C1AFC();           /* extern */
M2C_UNK func_005C1B44();                /* extern */
M2C_UNK func_005C1B68(); /* extern */
M2C_UNK func_005C1C80();                      /* extern */
M2C_UNK func_005C3090();                      /* extern */
M2C_UNK func_005C30C4();                       /* extern */
M2C_UNK func_005C4A74();                      /* extern */
M2C_UNK func_005C54C4();    /* extern */
M2C_UNK func_005C72C8();                      /* extern */
M2C_UNK func_005CAF5C();                      /* extern */
M2C_UNK func_005CB984();                      /* extern */
M2C_UNK func_005CD880();                      /* extern */
M2C_UNK func_005CD9B4();                      /* extern */
void func_005BD014();               /* static */
void *func_005BD168();                        /* static */
s32 func_005BD1AC();                                /* static */
u8 func_005BD230();                       /* static */
s128 func_005BD628();                /* static */
s32 func_005BE540();                      /* static */
void func_005BE7C8();                     /* static */
f32 func_005C1638();                      /* static */
void func_005C2650();             /* static */
void func_005C2A40();         /* static */
void func_005C31B8(); /* static */
void func_005C35F4(); /* static */
s32 func_005C5804();                    /* static */
void func_005C64EC();                     /* static */
s32 func_005C65E4();                      /* static */
s32 func_005C66DC();                      /* static */
void func_005C679C();                     /* static */
void func_005C8B88();                     /* static */
void func_005C8C08();                     /* static */
void func_005C8DA4();                     /* static */
s128 func_005CA178();                     /* static */
void func_005CA5C0();               /* static */
void func_005CA998();                     /* static */
void func_005CAD1C();      /* static */
void func_005CB68C();       /* static */
void func_005CB808(); /* static */
void func_005CCF30();                     /* static */
s32 func_005CD530(); /* static */
void func_005CD924();                     /* static */
extern f32 D_00635488;
extern s32 D_0064943C;
extern s32 D_0064991C;
extern s32 D_00649D60;
extern M2C_UNK D_00698E48;
extern s32 D_00699A00;
extern void *D_006A2E98;
extern s64 D_006A2F28;
extern M2C_UNK D_006A3298;
extern void *D_006B4368;
extern M2C_UNK D_006B43D8;
extern void *D_006B4400;
extern void *D_006B4438;
extern void *D_006B4448;
extern void *D_006B4480;
extern void *D_006B44B8;
extern M2C_UNK D_006B44F0;
extern void *D_006B4540;
extern void *D_006B4578;
extern M2C_UNK D_006B4598;
extern void *D_006B45A8;
extern M2C_UNK D_006B45E0;
extern void *D_006B4650;
extern void *D_006B4688;
extern void *D_006B46C0;
extern M2C_UNK (*D_006B46F8)(void *, M2C_UNK);
extern void *D_006B4710;
extern void *D_006B4748;
extern f32 D_006B4778;
extern void *D_006B4788;
extern void *D_006B47C0;
extern M2C_UNK D_006B47F8;
extern void *D_006B5628;
extern s128 D_00715AD0;
extern f32 D_00715B3C;
extern M2C_UNK D_00715B48;
extern f32 D_00715B60;
extern f32 D_00715B64;
extern f32 D_00715B68;
extern f32 D_00715B6C;
extern f32 D_00715BF0;
extern M2C_UNK D_00715C00;
extern M2C_UNK D_00715C20;
extern s128 D_00715C28;
extern s128 D_00715C38;
extern M2C_UNK D_00715C48;
extern f32 D_00715C4C;
extern f32 D_00715C50;
extern f32 D_00715C54;
extern M2C_UNK D_00715C60;
extern f32 D_00715C80;
extern f32 D_00715C84;
extern M2C_UNK D_00715CA0;
extern M2C_UNK D_00715CB0;
extern f32 D_00715CBC;
extern f32 D_00715CC0;
extern f32 D_00715CC4;
extern s128 D_00715CD0;
extern f32 D_00715CE0;
extern s128 D_00715CF0;
extern M2C_UNK D_00715D00;
extern f32 D_00715D20;
extern f32 D_00715D24;
extern f32 D_00715D28;
extern f32 D_00715D2C;
extern M2C_UNK D_00715D30;
extern M2C_UNK D_00715D50;
extern M2C_UNK D_00715D70;
extern M2C_UNK D_00715D88;
extern M2C_UNK D_00715D98;
extern M2C_UNK D_00715DB0;
extern M2C_UNK D_00715DC8;
extern M2C_UNK D_00715DD0;
extern f32 D_00715DE4;
extern f32 D_00715DE8;
extern f32 D_00715DEC;
extern f32 D_00715DF0;
extern f32 D_00715DF4;
extern f32 D_00715DF8;
extern f32 D_00715DFC;
extern f32 D_00715E00;
extern M2C_UNK D_00715E08;
extern M2C_UNK D_00715E18;
extern M2C_UNK D_00715E30;
extern M2C_UNK D_00715E48;
extern M2C_UNK D_00715E60;
extern M2C_UNK D_00715E78;
extern M2C_UNK D_00715E88;
extern M2C_UNK D_00715E98;
extern M2C_UNK D_00715EA8;
extern f32 D_00715EB8;
extern f32 D_00715EBC;
extern f32 D_00715EC0;
extern M2C_UNK D_00715EE0;
extern M2C_UNK D_00715EE8;
extern f32 D_00715EEC;
extern f32 D_00715EF0;
extern s128 D_00715F20;
extern M2C_UNK D_00715F30;
extern M2C_UNK D_00715F50;
extern s128 D_00715F60;
extern s128 D_00715F70;
extern s128 D_00715F80;
extern s128 D_00715F88;
extern M2C_UNK D_00715F90;
extern M2C_UNK D_00715FA0;
extern M2C_UNK D_00715FB0;
extern s128 D_00715FC0;
extern f32 D_00715FCC;
extern f32 D_00715FD0;
extern f32 D_00715FD4;
extern f32 D_00715FD8;
extern f32 D_00715FDC;
extern f32 D_00715FE0;
extern M2C_UNK D_00716070;
extern M2C_UNK D_00716090;
extern M2C_UNK D_007160B0;
extern M2C_UNK D_007160D0;
extern M2C_UNK D_007160F0;
extern M2C_UNK D_007160F8;
extern M2C_UNK D_00716100;
extern M2C_UNK D_00716108;
extern M2C_UNK D_00716130;
extern M2C_UNK D_00716140;
extern M2C_UNK D_00716158;
extern f32 D_00716188;
extern f32 D_0071618C;
extern M2C_UNK D_007162B0;
extern s128 D_007162D0;
extern M2C_UNK D_007162E0;
extern f32 D_00716344;
extern f32 D_00716348;
extern M2C_UNK D_00716350;
extern s128 D_007163D8;
extern f32 D_007163E4;
extern f32 D_007163E8;
extern M2C_UNK D_007163F0;
extern M2C_UNK D_00716410;
extern s128 D_00716430;
extern M2C_UNK D_00716440;
extern M2C_UNK D_00716450;
extern M2C_UNK D_00716460;
extern M2C_UNK D_00716470;
extern M2C_UNK D_00716480;
extern M2C_UNK D_00716490;
extern M2C_UNK D_007164A0;
extern M2C_UNK D_007164B0;
extern f32 D_007164BC;
extern f32 D_007164C0;
extern M2C_UNK D_007164C8;
extern f32 D_007164D0;
extern M2C_UNK D_007164E0;
extern M2C_UNK D_00716500;
extern M2C_UNK D_00716510;
extern f32 D_00716530;
extern M2C_UNK D_00716540;
extern M2C_UNK D_00716560;
extern M2C_UNK D_00716580;
extern M2C_UNK D_007165A0;
extern f32 D_007165C0;
extern f32 D_007165C4;
extern f32 D_007165D0;
extern f32 D_007165D4;
extern M2C_UNK D_007165E0;
extern f32 D_00716600;
extern f32 D_00716604;
extern f32 D_00716608;
extern s128 D_00716610;
extern f32 D_00716624;
extern f32 D_0071662C;
extern f32 D_00716630;
extern f32 D_00716634;
extern M2C_UNK D_00716640;
extern M2C_UNK D_00716660;
extern M2C_UNK D_00716680;
extern f32 D_007166A0;
extern f32 D_007166A4;
extern f32 D_007166A8;
extern f32 D_007166AC;
extern M2C_UNK D_007166B0;
extern M2C_UNK D_007166E0;
extern s128 D_007166E8;
extern s128 D_007166F8;
extern M2C_UNK D_00716710;
extern M2C_UNK D_00716730;
extern s128 D_007167F0;
extern f32 D_00716800;
extern M2C_UNK D_00716820;
extern M2C_UNK D_00716840;
extern M2C_UNK D_00716860;
extern M2C_UNK D_00716880;
extern M2C_UNK D_007168A0;
extern f32 D_007168C0;
extern f32 D_007168C4;
extern f32 D_007168C8;
extern s128 D_007168E0;
extern f32 D_007168EC;
extern f32 D_007168F0;
extern M2C_UNK D_00716900;
extern s128 D_00716908;
extern f32 D_00716910;
extern f32 D_00716914;
extern f32 D_00716918;
extern f32 D_0071691C;
extern f32 D_00716920;
extern M2C_UNK D_00716930;
extern s128 D_00716950;
extern f32 D_00716960;
extern f32 D_00716964;
extern M2C_UNK D_00716970;
extern M2C_UNK D_00716990;
extern M2C_UNK D_00716998;
extern M2C_UNK D_007169B0;
extern f32 D_007169D0;
extern f32 D_007169D4;
extern f32 D_007169D8;
extern f32 D_007169DC;
extern f32 D_007169E0;
extern f32 D_007169E4;
extern M2C_UNK D_00716A30;
extern M2C_UNK D_00716A50;
extern M2C_UNK D_00716A70;
extern M2C_UNK D_00716A90;
extern M2C_UNK D_00716AB0;
extern M2C_UNK D_00716AD0;
extern M2C_UNK D_00716AF0;
extern M2C_UNK D_00716B10;
extern s128 D_00716B18;
extern s128 D_00716B28;
extern s128 D_00716B38;
extern f32 D_00716B44;
extern f32 D_00716B48;
extern s128 D_00716BC0;
extern f32 D_00716BCC;
extern M2C_UNK D_00716CA0;
extern M2C_UNK D_00716CC0;
extern M2C_UNK D_00716CE0;
extern f32 D_00716D1C;
extern f32 D_00716D20;
extern f32 D_00716D24;
extern f32 D_00716D28;
extern M2C_UNK D_00716D30;
extern f32 D_00716D50;
extern f32 D_00716D54;
extern f32 D_00716D58;
extern f32 D_00716D5C;
extern f32 D_00716D60;
extern f32 D_00716D64;
extern f32 D_00716D68;
extern f32 D_00716D6C;
extern f32 D_00716D70;
extern f32 D_00716D74;
extern M2C_UNK D_00716D80;
extern s128 D_00716DA0;
extern s128 D_00716DC0;
extern s128 D_00716DE0;
extern s128 D_00716E00;
extern M2C_UNK D_00716E20;
extern M2C_UNK D_00716E40;
extern M2C_UNK D_00716E60;
extern M2C_UNK D_00716E80;
extern M2C_UNK D_00716EA0;
extern M2C_UNK D_00716EC0;
extern M2C_UNK D_00716EE0;
extern M2C_UNK D_00716F00;
extern s128 D_00716F08;
extern f32 D_00716F14;
extern f32 D_00716F18;
extern f32 D_00716F1C;
extern s128 D_00716F20;
extern f32 D_00716F30;
extern f32 D_00716F34;
extern f32 D_00716F38;
extern f32 D_00716F3C;
extern f32 D_00716F40;
extern f32 D_00716F4C;
extern f32 D_00716F50;
extern f32 D_00716F54;
extern M2C_UNK D_00716F60;
extern M2C_UNK D_00716F80;
extern M2C_UNK D_00716FA0;
extern f32 D_00716FD0;
extern f32 D_00716FD4;
extern f32 D_00716FD8;
extern f32 D_00716FDC;
extern M2C_UNK D_00716FE0;
extern M2C_UNK D_00717000;
extern M2C_UNK D_00717020;
extern M2C_UNK D_00717030;
extern f32 D_0071703C;
extern f32 D_00717040;
extern f32 D_00717044;
extern f32 D_00717048;
extern M2C_UNK D_00717078;
extern s128 D_00717080;
extern f32 D_00717088;
extern f32 D_0071708C;
extern f32 D_00717090;
extern s32 D_00717094;
extern f32 D_00717098;
extern f32 D_0071709C;
extern f32 D_007170A0;
extern s32 D_007170A4;
extern f32 D_007170A8;
extern f32 D_007170AC;
extern s128 D_007170E0;
extern s128 D_007170F0;
extern s128 D_00717100;
extern s128 D_00717110;
extern s128 D_00717128;
extern s128 D_00717138;
extern s128 D_00717148;
extern s128 D_00717158;
extern s128 D_00717168;
extern s128 D_00717178;
extern M2C_UNK32 D_00717184;
extern M2C_UNK D_007171D0;
extern f32 D_00717210;
extern f32 D_00717214;
extern f32 D_00717218;
extern M2C_UNK D_00717220;
extern f32 D_00717240;
extern s128 D_00717248;
extern M2C_UNK D_00717260;
extern f32 D_00717270;
extern f32 D_00717274;
extern f32 D_00717278;
extern f32 D_0071727C;
extern f32 D_00717280;
extern f32 D_00717284;
extern f32 D_00717288;
extern f32 D_0071728C;
extern f32 D_007172A0;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s128 D_00745050;
extern s128 D_00745070;
/*
Decompilation failure in function func_005BD1AC:
Found jr instruction at _chunk.s line 531, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_005BC874(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x30C) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x470) != 0) {
            M2C_FIELD(arg0, s128 *, 0x480) = (s128) M2C_FIELD(arg0, s128 *, 0x390);
        }
    }
}
#endif
