#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_003E8138 (.L003E815C). */
M2C_UNK func_003E35D8(M2C_UNK *);                   /* extern */
u8 func_003E39E0(s8, s8);                           /* extern */
M2C_UNK func_003E4480(M2C_UNK *, s32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_003E4FF8(M2C_UNK *, s32, M2C_UNK, s32); /* extern */
M2C_UNK func_003E5F08(s32, s32, s32);               /* extern */
s32 func_003E6BC0(void *);                          /* extern */
M2C_UNK func_003E75A8(s32, M2C_UNK);                /* extern */
M2C_UNK func_003E7D10(s32 *, s32 *, M2C_UNK *);     /* extern */
M2C_UNK func_003E7EE0(M2C_UNK *, s32);              /* extern */
M2C_UNK func_003E7F78(M2C_UNK *);                   /* extern */
M2C_UNK func_003E82F0(void *, void *);              /* extern */
M2C_UNK func_003E83F8(s32);                         /* extern */
M2C_UNK func_003E8C10(s32, s32);                    /* extern */
M2C_UNK func_003E8F88(M2C_UNK *, void *, s32, s32, s32); /* extern */
M2C_UNK func_003E9130(s32, void *, s32);            /* extern */
M2C_UNK func_003E95F0(s32, M2C_UNK, void *);        /* extern */
M2C_UNK func_003E96A8(void *, s32, s32, s32);       /* extern */
M2C_UNK func_003EA8D8(void *, s32, s32);            /* extern */
M2C_UNK func_003EA978(void *, s32);                 /* extern */
M2C_UNK func_003EAE18();                            /* extern */
M2C_UNK func_003EAE58(s32, void *, M2C_UNK);        /* extern */
void *func_003EAF50(void *, s32, s32);              /* extern */
s32 func_003EB120(s32 *, s32 *);                    /* extern */
s32 func_003EB2D8(s64 *, s32, s64 *);               /* extern */
s32 func_003EE9A0(void *);                          /* extern */
s32 func_003EF8B8(void *, M2C_UNK, M2C_UNK);        /* extern */
void *func_003EFB88(s32, s32);                      /* extern */
void *func_003EFC78(s32, s32);                      /* extern */
void *func_003EFCE0(void *, s32, s32);              /* extern */
void *func_003EFDA0(void *, s32, s32);              /* extern */
s32 func_003F0B50(s32 *, void *);                   /* extern */
void *func_003F1050(void *, s32 *, s32, M2C_UNK);   /* extern */
M2C_UNK func_003F1120(void *, s32 *, s32, s32);     /* extern */
s32 func_003F15E0(void *, s32 *, s32 *);            /* extern */
s32 func_003F2CE0(void *);                          /* extern */
M2C_UNK func_003F2D40(void *, M2C_UNK *);           /* extern */
M2C_UNK exit(M2C_UNK);                     /* extern */
M2C_UNK longjmp(void *, M2C_UNK);             /* extern */
s32 strlen(s32);                             /* extern */
void func_003E8030(M2C_UNK *arg0, M2C_UNK *arg2, void *arg3); /* static */
void func_003E8488(void *arg0, s32 arg1);           /* static */
void func_003E9770(s32 arg0, s32 arg1, s32 arg2, s32 arg3); /* static */
M2C_UNK func_003E9C20(void *, void *);              /* static */
extern M2C_UNK D_003E6730;
extern s8 *D_0069DD28;
extern M2C_UNK D_0069DD40;
extern M2C_UNK D_007244A0;
extern M2C_UNK D_007249A0;
extern M2C_UNK D_00724AA0;
extern M2C_UNK D_007259E8;
extern M2C_UNK D_00725CE8;
extern M2C_UNK D_007265F8;
extern s32 D_007267C8;
extern M2C_UNK D_007267D8;
extern M2C_UNK D_007267F0;
extern M2C_UNK D_00726818;
extern M2C_UNK D_00726878;
extern M2C_UNK D_00726DD8;
extern M2C_UNK D_0072C1A0;
extern M2C_UNK D_0072C1F0;
extern M2C_UNK func_003E5360;
/*
Decompilation failure in function func_003E9C20:
Found jr instruction at _chunk.s line 2166, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

M2C_UNK *func_003E7A68(void *arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_a0;

    temp_a1 = arg1 - 0xFA;
    if (temp_a1 >= 0) {
        temp_a0 = (temp_a1 * 8) + M2C_FIELD(arg0, s32 *, 8);
        if (M2C_FIELD(temp_a0, s32 *, 0) == 4) {
            return M2C_FIELD(temp_a0, s32 *, 4) + 0x10;
        }
        return &D_0072C1F0;
    }
    return &D_0072C1F0;
}
