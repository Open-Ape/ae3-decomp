#include "common.h"

typedef struct { s128 first, second; } Name;
extern void func_001E0D74(void *, const char *, ...);
extern void func_0035C4D0(void *, s32);
extern void *func_0035C5DC(void *, void ****);
extern s32 func_003704E8(s32);
extern s32 func_0037052C(s32);
extern s32 D_00697F90;
extern Name D_00714300;
extern char D_00714320[], D_00714340[];

void func_003622A8(s32 id, u8 mode)
{
    if (func_0037052C(id) & 0xFF) {
        Name current, other;
        func_0035C5DC(&current, (void ****)func_003704E8(id));
        /* matching device: preserve the second local name copy before the lookup. */
        other = D_00714300;
        func_0035C4D0((void *)func_003704E8(id), mode);
        func_001E0D74((void *)func_003704E8(D_00697F90), D_00714320, id);
    } else {
        func_001E0D74((void *)func_003704E8(D_00697F90), D_00714340, id);
    }
}
