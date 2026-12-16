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

void func_0018A9DC(s32 arg0, s32 arg1) {
    u8 sp[0x40];
    s32 temp_v0;
    void *temp_t7;

    func_0042BDA0(sp, 0x40, &D_006D09B0, arg1);
    temp_v0 = func_004C2A1C(&D_0063DD10, sp);
    temp_t7 = (u8 *)&D_0063DD10 + (temp_v0 * 8);
    if (temp_v0 >= 0) {
        func_0023DD94(arg0, M2C_FIELD(temp_t7, s32 *, 0x1328), M2C_FIELD(temp_t7, s32 *, 0x132C));
    }
}
