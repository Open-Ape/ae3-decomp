#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015DF6C(s32, s32);                    /* extern */
s32 func_001651E4();                                /* extern */
M2C_UNK func_0016525C(void *, s32);                 /* extern */
s32 func_001652A8(void *);                          /* extern */
void *func_0016533C(void *);                        /* extern */
M2C_UNK func_0017C614(void *, M2C_UNK);             /* extern */
M2C_UNK func_0017DD80(s32);                         /* extern */
M2C_UNK func_001818A8(s32);                         /* extern */
M2C_UNK func_00181A40();                            /* extern */
M2C_UNK func_00182D50(s32, M2C_UNK);                /* extern */
M2C_UNK func_00184410(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_00185B5C(s32, void *);                 /* extern */
M2C_UNK func_00188B1C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0018AA4C(s32);                         /* extern */
M2C_UNK func_0018B5E8(s32, M2C_UNK);                /* extern */
M2C_UNK func_0018BB84(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0018BD84(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018DD30(s32);                         /* extern */
M2C_UNK func_0018F10C(void *, void *);              /* extern */
M2C_UNK func_00192238(s32);                         /* extern */
s32 func_001BDE28();                                /* extern */
M2C_UNK func_0023DD94(s32, s32, s32);               /* extern */
M2C_UNK func_00246F88(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00267F8C(s32, void *);                 /* extern */
M2C_UNK func_0026AFD8(s32);                         /* extern */
M2C_UNK func_00275C90(void *);                      /* extern */
s32 func_00275ED4(s32, M2C_UNK);                    /* extern */
s32 func_00275FF8(s32);                             /* extern */
M2C_UNK func_00276DF4(s32, s32, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_00276F68(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00278014(s32);                         /* extern */
M2C_UNK func_002782E0(s32);                         /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_00319968(void *);                      /* extern */
s32 func_003199F8(void *, s32);                     /* extern */
M2C_UNK func_0035C5A0(s32);                         /* extern */
M2C_UNK func_0036252C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
M2C_UNK func_0042BDA0(void *, M2C_UNK, M2C_UNK *, s32); /* extern */
M2C_UNK func_00441F40(void *);                      /* extern */
M2C_UNK func_004C28F8(s32 *, s32);                  /* extern */
s32 func_004C2A1C(s32 *, void *);                   /* extern */
extern s32 D_0063DD10;
extern s32 D_0063F038;
extern M2C_UNK D_0063F1B0;
extern s32 D_0063F1E0;
extern s32 D_0063F1E4;
extern M2C_UNK D_0063F1F0;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006AA808;
extern M2C_UNK D_006AA858;
extern M2C_UNK D_006AA8B0;
extern M2C_UNK D_006D0890;
extern M2C_UNK D_006D09B0;
extern M2C_UNK D_00732B10;
extern M2C_UNK D_00732E40;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AA808;
    func_002801EC(M2C_FIELD(arg0, s32 *, 0x200), M2C_FIELD(arg0, s32 *, 0x204));
    if (release)
        func_0041A3B0(arg0);
}

void func_00182554(void *arg0) {
    destroy(arg0, 0);
}

void func_00182580(void *arg0) {
    destroy(arg0, 0);
}

void func_001825AC(void *arg0) {
    destroy(arg0, 1);
}
