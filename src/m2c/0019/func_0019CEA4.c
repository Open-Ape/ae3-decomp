#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015DF6C();                    /* extern */
s32 func_001651E4();                                /* extern */
M2C_UNK func_0016525C();                    /* extern */
s32 func_001652A8();                             /* extern */
void *func_0016533C();                           /* extern */
M2C_UNK func_0017C614();             /* extern */
M2C_UNK func_00180668();                      /* extern */
M2C_UNK func_001815B8();                            /* extern */
M2C_UNK func_0018194C();                     /* extern */
M2C_UNK func_00185B5C();                 /* extern */
M2C_UNK func_0018887C();                      /* extern */
M2C_UNK func_0018BD84();             /* extern */
M2C_UNK func_0018F10C();              /* extern */
s32 func_001BDE28();                                /* extern */
M2C_UNK func_0023DD94();               /* extern */
M2C_UNK func_00246F88();              /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_0026AFD8();                         /* extern */
M2C_UNK func_00275C90();                         /* extern */
s32 func_00275ED4();                    /* extern */
s32 func_00276380();            /* extern */
M2C_UNK func_00276DF4();  /* extern */
M2C_UNK func_002771C4(); /* extern */
s32 func_00277C40(void *, const void *);                     /* extern */
M2C_UNK func_002801EC();                    /* extern */
M2C_UNK func_00319968();                      /* extern */
s32 func_003199F8();                     /* extern */
M2C_UNK func_0035AB88();                 /* extern */
M2C_UNK func_0035C5A0();                         /* extern */
M2C_UNK func_0036252C();            /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_0041A3B0();                         /* extern */
M2C_UNK func_0041A3D8();                         /* extern */
M2C_UNK func_0042BDA0(); /* extern */
M2C_UNK func_00441F40();                      /* extern */
M2C_UNK func_004C28F8();              /* extern */
s32 func_004C2A1C();               /* extern */
extern M2C_UNK D_0063DD10;
extern M2C_UNK D_0063F1B0;
extern s32 D_0063F1E0;
extern s32 D_0063F1E4;
extern M2C_UNK D_0063F1F0;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A77F0;
extern M2C_UNK D_006AA808;
extern M2C_UNK D_006AB688;
extern M2C_UNK D_006AB6F8;
extern M2C_UNK D_006AB9B8;
extern M2C_UNK D_006ABF08;
extern M2C_UNK D_006AC338;
extern M2C_UNK D_006AC3F8;
extern M2C_UNK D_006D0890;
extern M2C_UNK D_006D09B0;
extern s8 D_0072C890;
extern M2C_UNK *D_0072C920;

void func_0019CEA4(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    func_0035AB88(sp, arg2);
    temp_v0 = func_00277C40((void *)arg1, sp);
    M2C_FIELD(arg0, s32 *, 0xE0) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
}
