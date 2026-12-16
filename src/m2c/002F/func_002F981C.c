#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_00165578();     /* extern */
M2C_UNK func_001E744C();                /* extern */
M2C_UNK func_001E7484();                /* extern */
M2C_UNK func_001E7490();                /* extern */
M2C_UNK func_001E74CC();                /* extern */
M2C_UNK func_001E7510();                /* extern */
M2C_UNK func_001E7708();                /* extern */
s32 func_001E8BE8();     /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00254E68();                 /* extern */
M2C_UNK func_00254FF0();                         /* extern */
M2C_UNK func_00256CD0();                      /* extern */
void *func_00256F00();                           /* extern */
M2C_UNK func_002573CC();                      /* extern */
M2C_UNK func_0025744C(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_002578F0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_00257C78();                      /* extern */
M2C_UNK func_00257D1C();                      /* extern */
M2C_UNK func_002580AC();                      /* extern */
M2C_UNK func_0025AD04();                      /* extern */
M2C_UNK func_0025B1BC();           /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0(M2C_UNK (***)(M2C_UNK));      /* extern */
void *func_0025B758();                     /* extern */
M2C_UNK func_0025B980(M2C_UNK (***)(M2C_UNK **));   /* extern */
M2C_UNK func_0025B9F4(M2C_UNK (***)(M2C_UNK **), void *, M2C_UNK); /* extern */
M2C_UNK func_0025D618();                         /* extern */
s32 func_0025D6A4();                        /* extern */
M2C_UNK func_0025D738();                    /* extern */
M2C_UNK func_0025D878();           /* extern */
void *func_0025DEA4();                 /* extern */
M2C_UNK func_0026706C();                         /* extern */
M2C_UNK func_00267658();                            /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_00275C90(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_00275DD8();  /* extern */
M2C_UNK func_00275F78(); /* extern */
M2C_UNK func_002767F4();                      /* extern */
s32 func_00276B68(); /* extern */
M2C_UNK func_00277138(); /* extern */
M2C_UNK func_002773BC();                      /* extern */
f32 func_002773D4();        /* extern */
s32 func_00281870();                      /* extern */
M2C_UNK func_002818B8();     /* extern */
M2C_UNK func_002819B0();     /* extern */
M2C_UNK func_00283D30(); /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0028E6A4();                      /* extern */
M2C_UNK func_0028E700(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0028EA44(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0028EB48();        /* extern */
s8 func_002EF308(M2C_UNK (***)(M2C_UNK **), f32);   /* extern */
M2C_UNK func_002EFD04();                    /* extern */
M2C_UNK func_0035AB88();            /* extern */
M2C_UNK func_0035E474();                         /* extern */
M2C_UNK func_0035E638();                /* extern */
M2C_UNK func_003647B8();                            /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
f32 func_0036DEC8();                             /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
u16 func_003713F8();                      /* extern */
M2C_UNK func_00371424();             /* extern */
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));      /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK func_00441F40();                      /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
M2C_UNK func_00552F0C();                   /* extern */
M2C_UNK func_0055505C(M2C_UNK (***)(M2C_UNK **), M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00555134(); /* extern */
M2C_UNK func_0055520C(); /* extern */
M2C_UNK func_005563B0(M2C_UNK (***)(M2C_UNK **), M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00556488(M2C_UNK (***)(M2C_UNK **), M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00556560(M2C_UNK (***)(M2C_UNK **), M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK memcpy(s32, s32, M2C_UNK);                  /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
extern s32 D_006B09D8;

typedef struct {
    void *vt;
    u8 pad[0x234];
    u8 sub[0x528];
    s32 h;
} T2F;

static inline __attribute__((always_inline)) void destroy(T2F *arg0, int release) {
    arg0->vt = &D_006B09D8;
    if (func_0037052C(arg0->h) & 0xFF) {
        func_001F0268(func_003704E8(arg0->h));
    }
    func_0028EA44(arg0->sub);
    func_00288530(3);
    func_0028E700(arg0->sub);
    func_0025B5F0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_002F9724(T2F *arg0) {
    destroy(arg0, 0);
}

void func_002F97A0(T2F *arg0) {
    destroy(arg0, 0);
}

void func_002F981C(T2F *arg0) {
    destroy(arg0, 1);
}
