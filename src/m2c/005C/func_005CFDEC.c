#include "common.h"
#include "m2c_ee_packed.h"

typedef struct Mat { u128 r[4]; } Mat;
typedef struct Obj {
    u8 pad0[0x58];
    u8 timer[0x1E0 - 0x58];
    Mat mat;
} Obj;

extern s128 D_007174C0;
f32 func_0037A6E4(void *);

s32 func_005CFDEC(Obj *p, s128 key, Mat *out)
{
    if (1.0f < func_0037A6E4(p->timer)) {
        /* matching device: include/m2c_ee_packed.h compare helper (pceqw/ppach/nor/sltiu) */
        if (m2c_ee_eq128(key, D_007174C0)) {
            *out = p->mat;
            return 1;
        }
    }
    return 0;
}
