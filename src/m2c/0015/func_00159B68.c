#include "common.h"

extern s32 D_00635470;
extern s32 D_00635474;
extern s32 D_00635478;
extern s32 D_0063547C;
extern s32 D_00635480;
extern f32 D_00635484;
extern f32 D_00635488;

s32 func_00159AEC(void *);

#ifdef VERSION_SCPS_15096
void func_00159B68(void *path)
#else
void func_00159B68(s32 a0, void **a1)
#endif
{
    D_00635470 = 2;
#ifdef VERSION_SCPS_15096
    D_00635474 = func_00159AEC(path);
#else
    D_00635474 = func_00159AEC(*a1);
#endif
    D_0063547C = 3;
#ifdef VERSION_SCES_53642
    D_00635480 = 1;
    D_00635484 = 50.0f;
    D_00635488 = 1.0f / 50.0f;
    D_00635478 = 0;
#else
    D_00635484 = 59.94f;
    D_00635488 = 1.0f / 59.94f;
    D_00635478 = 0;
    D_00635480 = 0;
#endif
}
