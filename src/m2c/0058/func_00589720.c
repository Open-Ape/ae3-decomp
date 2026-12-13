#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
M2C_UNK func_001015D0(s32);                         /* extern */
M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
M2C_UNK func_0020B498();                            /* extern */
M2C_UNK func_0020B628();                            /* extern */
s32 func_0020BA94();                                /* extern */
M2C_UNK func_002465D0(s32);                         /* extern */
M2C_UNK func_0024B92C();                            /* extern */
M2C_UNK func_0024BB00(M2C_UNK *);                   /* extern */
s32 func_002A1988();                                /* extern */
M2C_UNK func_003196A8();                            /* extern */
M2C_UNK func_0031A240(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0031CA40(void *);                      /* extern */
M2C_UNK func_0031CFF4(s32, s32);                    /* extern */
M2C_UNK func_0031D6E8(s32, s32);                    /* extern */
M2C_UNK func_0031E1E4(s32);                         /* extern */
M2C_UNK func_0031E228(s32);                         /* extern */
M2C_UNK func_003214CC(void *);                      /* extern */
M2C_UNK func_00323114();                            /* extern */
M2C_UNK func_00323730(M2C_UNK **);                  /* extern */
M2C_UNK func_00323A38(s32, M2C_UNK);                /* extern */
M2C_UNK func_00324648(M2C_UNK **);                  /* extern */
M2C_UNK func_00325A74();                            /* extern */
M2C_UNK func_0032744C(M2C_UNK);                     /* extern */
M2C_UNK func_00332734(M2C_UNK **);                  /* extern */
M2C_UNK func_0033A1D0(void *);                      /* extern */
M2C_UNK func_0033A950(s32, s32);                    /* extern */
M2C_UNK func_0033AAEC(s32);                         /* extern */
M2C_UNK func_0033C0E8();                            /* extern */
void *func_00344D90(s32);                           /* extern */
M2C_UNK func_0034C8D8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0034C9A8(s32);                         /* extern */
M2C_UNK func_0034CB08(M2C_UNK **);                  /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_00352A28(void *);                      /* extern */
M2C_UNK func_00352A6C(void *);                      /* extern */
M2C_UNK func_00353704(s32);                         /* extern */
M2C_UNK func_003555C4(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
M2C_UNK func_00428B80(M2C_UNK *);                   /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
s32 func_0057EF3C(s32, void *, s32, s32);           /* extern */
s32 func_0057EFD0(s32, void *, s32, s32);           /* extern */
M2C_UNK func_0057FBC8();                            /* extern */
M2C_UNK func_00580CB0(s32);                         /* extern */
M2C_UNK func_0058440C(void *);                      /* extern */
void func_0057F5D4(M2C_UNK **arg0);                 /* static */
void func_0057FB78(void *arg0);                     /* static */
void func_00580FC4(void *arg0);                     /* static */
void func_00584E50(void *arg0);                     /* static */
extern u8 D_00635548;
extern M2C_UNK D_00696D88;
extern s32 D_00696E88;
extern s32 D_0069712C;
extern s32 D_00697130;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006B1910;
extern M2C_UNK D_006B1A08;
extern M2C_UNK D_006B1B00;
extern M2C_UNK D_006B1B28;
extern M2C_UNK D_006B1BA0;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1BE0;
extern M2C_UNK D_006B1C20;
extern M2C_UNK D_006B1C40;
extern M2C_UNK D_006B1CF8;
extern M2C_UNK D_006B1D20;
extern M2C_UNK D_006B1D68;
extern M2C_UNK D_006B1D88;
extern M2C_UNK D_006B1DF8;
extern M2C_UNK D_006B1E20;
extern M2C_UNK D_006B1E90;
extern M2C_UNK D_006B1ED0;
extern M2C_UNK D_006B1F40;
extern M2C_UNK D_006B1FA8;
extern M2C_UNK D_006B1FC8;
extern M2C_UNK D_006B2020;
extern M2C_UNK D_006B3CE0;
extern M2C_UNK D_006B3D70;
extern s8 D_0072D390;
extern M2C_UNK D_00772180;
extern M2C_UNK func_0031A3C8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1ED0;
    func_003555C4(M2C_FIELD(arg0, void **, 0x20) + 0x10);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 0x84C) = 0;
    func_0034CB08(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_005896D8(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00589720(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
