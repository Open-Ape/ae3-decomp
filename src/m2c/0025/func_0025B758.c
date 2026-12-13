#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                                /* extern */
void *func_0016533C(s32);                           /* extern */
M2C_UNK func_0025B424(s32);                         /* extern */
void **func_0025B66C(void *);                       /* extern */
s32 func_0025DC98();                                /* extern */
M2C_UNK func_0025EF28(s32, s32);                    /* extern */
M2C_UNK func_0025F04C(M2C_UNK *);                   /* extern */
M2C_UNK func_0026012C(s32);                         /* extern */
M2C_UNK func_002602F4(s32, s32);                    /* extern */
M2C_UNK func_00260534(s32, s32);                    /* extern */
s32 func_002631EC(s32);                             /* extern */
s32 func_00263480(s32);                             /* extern */
s32 func_0026355C(s32);                             /* extern */
M2C_UNK func_002639A4(M2C_UNK **);                  /* extern */
M2C_UNK func_00263B08(M2C_UNK **);                  /* extern */
M2C_UNK func_00263D20(M2C_UNK **);                  /* extern */
M2C_UNK func_00265948(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, void *);           /* extern */
M2C_UNK func_0036252C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0036CD84(M2C_UNK **, s32, s32, s32);   /* extern */
M2C_UNK func_0036D5A8(M2C_UNK *);                   /* extern */
M2C_UNK func_0036D7FC(M2C_UNK *);                   /* extern */
M2C_UNK func_0036D8C8(M2C_UNK *, void *);           /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036F274(void *, s32);                 /* extern */
s32 func_003713F8(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
M2C_UNK sprintf(void *, M2C_UNK *, s32);      /* extern */
s32 strncmp(M2C_UNK **, M2C_UNK *, M2C_UNK);  /* extern */
M2C_UNK func_0050CB78(void *);                      /* extern */
M2C_UNK func_0050DC70(void *);                      /* extern */
M2C_UNK func_0050DCA0(void *);                      /* extern */
s32 *func_0050ED80(s32);                            /* extern */
M2C_UNK func_0050ED94(void *, s32);                 /* extern */
M2C_UNK func_0050F028(s32);                         /* extern */
M2C_UNK func_0050F1B4(s32);                         /* extern */
M2C_UNK func_0050F340(s32);                         /* extern */
M2C_UNK func_0050F3C0(s32);                         /* extern */
M2C_UNK func_0050F438(s32);                         /* extern */
M2C_UNK func_0050F5AC(s32);                         /* extern */
M2C_UNK func_005109E0(M2C_UNK **, void *, void *);  /* extern */
M2C_UNK func_00512610(s32);                         /* extern */
M2C_UNK func_00513310(void *);                      /* extern */
M2C_UNK func_00513388(M2C_UNK **);                  /* extern */
M2C_UNK func_005133F8(M2C_UNK **);                  /* extern */
M2C_UNK func_0051365C(M2C_UNK **, s32, s32);        /* extern */
M2C_UNK func_00514384(M2C_UNK **);                  /* extern */
M2C_UNK func_005143A8(s32, s32);                    /* extern */
void func_0025B844(void *arg0);                     /* static */
void *func_0025C2FC(void *arg0, s32 arg1, s32 arg2, s32 *arg3); /* static */
void func_0025EAAC(void *arg0);                     /* static */
void func_0025ECA0(void *arg0);                     /* static */
void func_00267800();                               /* static */
extern M2C_UNK **D_006496D8;
extern M2C_UNK D_006496E0;
extern M2C_UNK D_006AF410;
extern M2C_UNK D_006AF578;
extern M2C_UNK D_006AF5D0;
extern M2C_UNK D_006EBBD0;
extern M2C_UNK D_006ECA00;
extern M2C_UNK D_0072D458;
extern M2C_UNK *D_0073F2A0;
extern s8 D_0073F7C8;
extern M2C_UNK D_0073F7D0;
extern s8 D_0073F7E0;
extern M2C_UNK *D_0073F7E8;

void **func_0025B758(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x214) = 0;
    func_0050CB78(arg0 + 0x220);
    M2C_FIELD(arg0, void **, 0x230) = (void *) (arg0 + 4);
    return func_0025B66C(arg0);
}
