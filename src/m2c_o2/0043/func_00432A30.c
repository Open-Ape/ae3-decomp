#include "common.h"
#include "m2c_macros.h"

M2C_UNK __malloc_lock();                            /* extern */
M2C_UNK __malloc_unlock(void *);                    /* extern */
s32 __muldi3(u64, s32);                             /* extern */
M2C_UNK __sinit(void *);                            /* extern */
M2C_UNK __smakebuf(void *);                         /* extern */
s32 __swsetup(void *);                              /* extern */
s64 __umoddi3(u64, s32);                            /* extern */
M2C_UNK _free_r(void *, void *);                    /* extern */
M2C_UNK _fwalk(void *, M2C_UNK *);                  /* extern */
void *_malloc_r(void *, void *);                    /* extern */
M2C_UNK _vfprintf_r(void *, s32, M2C_UNK);          /* extern */
M2C_UNK dptofp(s32);                                /* extern */
s32 fflush(void *);                                 /* extern */
u64 func_00422D30(u64, u64);                        /* extern */
s64 func_00423E88(s64, s64);                        /* extern */
s32 func_0042B9E0(s32);                             /* extern */
s32 func_0042F258(void *, M2C_UNK *, s32);          /* extern */
s32 func_0042FFB0(void *, M2C_UNK *, s64 *);        /* extern */
M2C_UNK func_00433F10(s32 *, s16, M2C_UNK, M2C_UNK); /* extern */
s32 func_004361C8(s32);                             /* extern */
M2C_UNK memcpy(void *, void *, u32);                /* extern */
s32 read(s32, s32, s32);                            /* extern */
s32 strchr(s32, s32);                               /* extern */
s32 strlen(s32, s32, s32, s32);                     /* extern */
s64 write(s16, s32, s32);                           /* extern */
s32 func_0042D580(void *, s32, s32);                /* static */
M2C_UNK func_004318B0(void *, void *, s32, s64 *, s32, s32, M2C_UNK *, s32, s32, void *); /* static */
s64 func_004328C0(s32 *arg0, s16 arg1, s32 arg2, s32 arg3); /* static */
void *func_00434FC0(void *arg0, void *arg1, u32 arg2); /* static */
extern void *D_006A1300;
extern M2C_UNK D_006A1310;
extern void *D_006A1318;
extern M2C_UNK D_0072A400;
extern M2C_UNK D_0072B1E8;
extern s32 D_0072D660;
extern M2C_UNK func_0042B6E0;
extern M2C_UNK func_0042BF00;
/*
Decompilation failure in function func_0042C730:
Found jr instruction at _chunk_41464.s line 534, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0042D580:
Found jr instruction at _chunk_41464.s line 1139, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0042F2D0:
Found jr instruction at _chunk_41464.s line 3433, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_004318B0:
Found jr instruction at _chunk_41464.s line 4545, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_00432A30(s32 *arg0, s32 arg1) {
    D_0072D660 = 0;
    if (func_004361C8(arg1) == -1) {
        if (D_0072D660 != 0) {
            *arg0 = D_0072D660;
        }
    }
}
