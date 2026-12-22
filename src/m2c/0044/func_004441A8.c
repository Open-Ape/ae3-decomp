#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8(s32);                         /* extern */
M2C_UNK func_0010ACA8(void *);                      /* extern */
M2C_UNK func_0010CD14(s32);                         /* extern */
M2C_UNK func_00111C04();                            /* extern */
M2C_UNK func_0020B3F4(s32, s32);                    /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
s32 dpsub(M2C_UNK, s32);                    /* extern */
s32 dpcmp(M2C_UNK);                         /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00435700(s32);                         /* extern */
M2C_UNK func_00435720(s32, s32, s32);               /* extern */
M2C_UNK func_00435730(s32, s32, s32, s32);          /* extern */
M2C_UNK func_00435790(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK func_00435A00(void *);                      /* extern */
s32 func_00435AE0(M2C_UNK *, M2C_UNK *, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_00435B00(s32);                         /* extern */
M2C_UNK func_00435B20(s32);                         /* extern */
M2C_UNK func_00435B80(u32 *);                       /* extern */
M2C_UNK func_00435B90(u32 *);                       /* extern */
s32 func_00435EF0(M2C_UNK);                         /* extern */
M2C_UNK func_00435F00(s32, s32);                    /* extern */
s32 func_00435F40();                                /* extern */
M2C_UNK func_00435F50();                            /* extern */
M2C_UNK func_00435F60();                            /* extern */
M2C_UNK InitThread();                            /* extern */
M2C_UNK func_00438BC0();                            /* extern */
M2C_UNK _sceSifSendCmd(M2C_UNK, s32, void *);        /* extern */
s32 sceSifCallRpc(M2C_UNK *, M2C_UNK, M2C_UNK, s32 *, s32); /* extern */
M2C_UNK sceSifExecRequest(void *);                      /* extern */
M2C_UNK _sceCallCode(M2C_UNK);                     /* extern */
M2C_UNK _sceSifLoadModuleBuffer(void *);                      /* extern */
M2C_UNK _sceSifLoadModule(void *);                      /* extern */
M2C_UNK _sceSifLoadElfPart(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK InitTLBFunctions();                            /* extern */
s32 func_0043F558();                                /* extern */
M2C_UNK InitTLB32MB();                            /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_0043FC78(void *, s32, M2C_UNK);        /* extern */
M2C_UNK InitSystemCallTableAddress();                            /* extern */
M2C_UNK InitExecPS2();                            /* extern */
s32 SetArg(M2C_UNK *, s32, s32);             /* extern */
M2C_UNK func_00440198();                            /* extern */
M2C_UNK InitAlarm();                            /* extern */
M2C_UNK SetT2(M2C_UNK, s32);                /* extern */
M2C_UNK InitTimer(M2C_UNK);                     /* extern */
M2C_UNK StartTimerSystemTime();                            /* extern */
s32 iFreeTimerCounter(s32);                             /* extern */
s32 iStartTimerCounter(s32);                             /* extern */
s32 iStopTimerCounter(s32);                             /* extern */
M2C_UNK sceSifExecNotifyHandler(M2C_UNK, M2C_UNK);            /* extern */
s32 __fixunsdfdi(s32, s32);                        /* extern */
M2C_UNK func_00444234(s32);                         /* extern */
M2C_UNK func_00444444(s32);                         /* extern */
M2C_UNK func_00444658(s32);                         /* extern */
M2C_UNK func_0044496C(s32);                         /* extern */
M2C_UNK func_00444A24(s32);                         /* extern */
void func_00441B70();                               /* static */
extern s32 D_006A1794;
extern s32 D_006A181C;
extern s32 D_006A1824;
extern s32 D_006A1828;
extern s32 D_006A182C;
extern s32 D_006A1834;
extern s32 D_006A1838;
extern s32 D_006A1B70;
extern s32 D_006A1BB8;
extern s32 D_006A1E90;
extern s32 D_006A1EA8;
extern s32 D_006A1EAC;
extern s64 D_006A2E20;
extern s32 D_006A2E28;
extern void *D_006A2E38;
extern M2C_UNK *D_006A2E40;
extern u32 D_006A2E44;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A2ED0;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A31E0;
extern M2C_UNK D_006A31E8;
extern M2C_UNK D_006A3298;
extern M2C_UNK D_0072B5D0;
extern M2C_UNK D_0072B5E0;
extern M2C_UNK D_0072B658;
extern M2C_UNK D_0072B888;
extern M2C_UNK D_0072B940;
extern M2C_UNK D_0072B950;
extern M2C_UNK D_0072B960;
extern M2C_UNK D_0076D4C0;
extern M2C_UNK D_0076D6E8;
extern M2C_UNK D_0076D7C0;
extern s32 D_0076D800;
extern s32 D_0076D840;
extern M2C_UNK D_0076DBA8;
extern M2C_UNK D_00770E80;
extern M2C_UNK *D_00771280;
extern M2C_UNK D_00771288;
extern M2C_UNK _kTLBException;

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

void func_004441A8(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;

    func_00103DD8(arg0 + AT(0x10));
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, AT(0x210));
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, AT(0x214));
    M2C_FIELD(arg0, M2C_UNK ***, AT(0x210)) = NULL;
    if (temp_s0_2 != NULL) {
        func_00275BC4(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, M2C_UNK ***, AT(0x214)) = NULL;
    func_0010ACA8(arg0 + AT(0x2B0));
}
