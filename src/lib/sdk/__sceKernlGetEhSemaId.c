#include "common.h"

extern s32 (*D_0069C0B8)(s32, s32);
extern s32 (**D_00746DF8)(s32, s32, s32, s32);
extern s32 D_006A1EAC;

s32 __sceKernlGetEhSemaId(void) {
    return D_006A1EAC;
}
