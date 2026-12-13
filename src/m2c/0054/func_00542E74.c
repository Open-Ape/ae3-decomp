#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
M2C_UNK func_001015D0(M2C_UNK *);                   /* extern */
M2C_UNK func_0015A63C(void *);                      /* extern */
M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_001EE420();                            /* extern */
M2C_UNK func_0020B498();                            /* extern */
M2C_UNK func_0020B628(M2C_UNK **);                  /* extern */
s32 func_0020BA94();                                /* extern */
s32 func_00221668(s32);                             /* extern */
M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_0024B830(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_00267E74(s32);                         /* extern */
M2C_UNK func_0026F17C();                            /* extern */
M2C_UNK func_0027242C(s32, void *, M2C_UNK *, void *); /* extern */
M2C_UNK func_00275C90(M2C_UNK **);                  /* extern */
s32 func_00281870();                                /* extern */
M2C_UNK func_002819FC(s32);                         /* extern */
M2C_UNK func_0028419C();                            /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
s32 func_0029D7E8();                                /* extern */
M2C_UNK func_002A7AF8(M2C_UNK **);                  /* extern */
M2C_UNK func_002B4490(void *);                      /* extern */
M2C_UNK func_002C5E18(s32);                         /* extern */
s32 func_002EB150();                                /* extern */
M2C_UNK func_00319834(s32);                         /* extern */
M2C_UNK func_00319968(void *);                      /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0038ADB4(s32);                         /* extern */
M2C_UNK func_0038BE20(M2C_UNK *);                   /* extern */
M2C_UNK func_0038D4FC(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3D8(M2C_UNK *);                   /* extern */
s32 func_0041B800(M2C_UNK);                         /* extern */
s32 strcmp(void *, s32);                     /* extern */
M2C_UNK func_00441F40(s32);                         /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
M2C_UNK func_0049C148(void **);                     /* extern */
M2C_UNK func_004D9A50(void *);                      /* extern */
M2C_UNK func_0053395C();                            /* extern */
M2C_UNK func_00535508();                            /* extern */
M2C_UNK func_0053AC18();                            /* extern */
M2C_UNK func_0053FCF8();                            /* extern */
M2C_UNK func_0054240C(s32);                         /* extern */
M2C_UNK func_00542F40(s32);                         /* extern */
M2C_UNK func_00544868(s32, s32);                    /* extern */
M2C_UNK func_0054BB8C(void *, s32);                 /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626FB0(void *, void *);              /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */
M2C_UNK func_00627FC0(void *, void *);              /* extern */
void func_0053ADE8(M2C_UNK **arg0);                 /* static */
void func_0053AE38(M2C_UNK **arg0);                 /* static */
void func_0053AE50(s32 arg0, void *arg1);           /* static */
void func_0053AEBC(void *arg1, M2C_UNK);            /* static */
void func_00542274(void *arg1, M2C_UNK);            /* static */
void func_0054230C(void *arg1, M2C_UNK);            /* static */
extern u8 D_00635548;
extern void *D_00649434;
extern s32 D_00649D60;
extern M2C_UNK D_00692560;
extern void *D_00692720;
extern s32 D_006931C8;
extern s32 D_006931D0;
extern s32 D_006939C8;
extern void *D_006939CC;
extern s32 D_006939D0;
extern void *D_00693C84;
extern s32 D_00693C8C;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006A5AE8;
extern s32 D_006A5B08;
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006B0300;
extern M2C_UNK D_006B0318;
extern M2C_UNK D_006B0348;
extern M2C_UNK D_006B0390;
extern M2C_UNK D_006B03B8;
extern M2C_UNK D_006B0410;
extern M2C_UNK D_006B0430;
extern M2C_UNK D_006B0488;
extern M2C_UNK D_006B04A0;
extern M2C_UNK D_006B05D8;
extern M2C_UNK D_006B0660;
extern M2C_UNK D_006B0790;
extern M2C_UNK D_006B07B0;
extern M2C_UNK D_006B08C8;
extern M2C_UNK D_006B08E8;
extern M2C_UNK D_006B0910;
extern M2C_UNK D_006B0938;
extern M2C_UNK D_007013C0;
extern M2C_UNK D_007013F8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **var_a0;
    M2C_UNK **var_a0_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0390;
    var_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x140);
loop_1:
    if (var_a0 != NULL) {
        temp_s0 = M2C_FIELD(var_a0, M2C_UNK ***, 0x74);
        func_0041A3B0(var_a0);
        var_a0 = temp_s0;
        goto loop_1;
    }
    var_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x144);
loop_5:
    if (var_a0_2 != NULL) {
        temp_s0_2 = M2C_FIELD(var_a0_2, M2C_UNK ***, 0xB8);
        func_0041A3B0(var_a0_2);
        var_a0_2 = temp_s0_2;
        goto loop_5;
    }
    D_00692720 = NULL;
    func_0020B628(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00542E00(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00542E74(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
