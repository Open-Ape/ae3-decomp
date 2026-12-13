#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
M2C_UNK func_001015D0(M2C_UNK *);                   /* extern */
M2C_UNK func_001EE420();                            /* extern */
s32 func_001EEE34();                                /* extern */
M2C_UNK func_001EF33C(M2C_UNK **);                  /* extern */
M2C_UNK func_001EFDB4(s32, M2C_UNK);                /* extern */
M2C_UNK func_0020B114();                            /* extern */
M2C_UNK func_0020B628();                            /* extern */
M2C_UNK func_0024D358(M2C_UNK **);                  /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_00258398(M2C_UNK **);                  /* extern */
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_002885D8(M2C_UNK, M2C_UNK *);              /* extern */
M2C_UNK func_002B4490(void *);                      /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0036C308();                            /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036EE10();                            /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_00378190(M2C_UNK **);                  /* extern */
M2C_UNK func_003785C8(s32);                         /* extern */
M2C_UNK func_00378728(s32);                         /* extern */
s32 func_0037A8AC(s32);                             /* extern */
M2C_UNK func_0038C16C(void *);                      /* extern */
M2C_UNK func_0038C18C(void *);                      /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_0042BDA0(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
s32 strcmp(s32, M2C_UNK *);                  /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
void *func_0044E420(M2C_UNK);                       /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_004A0410(void *);                      /* extern */
M2C_UNK func_004CFBBC(s32);                         /* extern */
M2C_UNK func_004D45D8(s32);                         /* extern */
M2C_UNK func_004D52B4(s32);                         /* extern */
M2C_UNK func_004D6118(M2C_UNK *);                   /* extern */
M2C_UNK func_004D9A50(void *);                      /* extern */
M2C_UNK func_004DA294(void *);                      /* extern */
M2C_UNK func_004DAE44(s32);                         /* extern */
M2C_UNK func_004DB5F0(void *);                      /* extern */
M2C_UNK func_004DBEFC(void *);                      /* extern */
M2C_UNK func_004DCD78(M2C_UNK *);                   /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */
M2C_UNK func_00627FC0(void *, void *);              /* extern */
void func_004CEB5C(void **arg0);                    /* static */
void func_004CEC98(s32 arg0, void *arg1);           /* static */
void func_004CED4C(void *arg1, M2C_UNK);            /* static */
void func_004D021C(u32 arg1, u32 arg2);             /* static */
extern s32 D_006478C0;
extern s32 D_006478C4;
extern M2C_UNK D_00647998;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A32A8;
extern M2C_UNK **D_006A3320;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006A8A68;
extern M2C_UNK D_006AD648;
extern M2C_UNK D_006AD668;
extern M2C_UNK D_006AD780;
extern M2C_UNK D_006AD7F0;
extern M2C_UNK D_006AD860;
extern M2C_UNK D_006AD878;
extern M2C_UNK D_006AD958;
extern M2C_UNK D_006AD980;
extern M2C_UNK D_006ADA40;
extern M2C_UNK D_006ADA70;
extern M2C_UNK D_006ADAA8;
extern M2C_UNK D_006ADAE0;
extern M2C_UNK D_006ADB48;
extern M2C_UNK D_006ADBB0;
extern M2C_UNK D_006ADC08;
extern M2C_UNK D_006ADC40;
extern M2C_UNK D_006ADC78;
extern M2C_UNK D_006ADC90;
extern M2C_UNK D_006ADCD8;
extern M2C_UNK D_006ADD18;
extern M2C_UNK D_006ADD48;
extern M2C_UNK D_006DE998;
extern M2C_UNK D_006DE9A8;
extern M2C_UNK D_006DFC20;
extern M2C_UNK D_006DFC30;
extern M2C_UNK D_006E0058;
extern s8 D_0072D3C8;
extern M2C_UNK D_00772030;
extern M2C_UNK D_00772140;
/*
Decompilation failure in function func_004DD010:
Cannot find branch target func_004DD010
*/

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADC40;
    func_0020B114();
    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(temp_s0, u8 *, 0x3A2) != 0) {
        if (func_0037052C(M2C_FIELD(temp_s0, s32 *, 0x454)) & 0xFF) {
            func_003622A8(M2C_FIELD(temp_s0, s32 *, 0x454), 1);
        }
        M2C_FIELD(temp_s0, s32 *, 0x44C) = 0;
    }
    func_00378190(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_004DC9C4(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_004DCA34(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
