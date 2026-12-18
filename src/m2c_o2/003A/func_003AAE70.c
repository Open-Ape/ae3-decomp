#include "common.h"

typedef struct { u128 rows[3]; } Transform;
typedef struct { u8 pad[0x24]; f32 *times; } Animation;
typedef struct Keys Keys;
typedef union { u16 *p[2]; u64 pair; } KeyPair;

extern u16 *func_003AC068(Keys *, f32 *, f32);
extern s32 func_003ABF68(u16 *, Transform *, s32, Animation *, f32);
extern void func_003AB7A8(Transform *, Transform *, Transform *, f32);

/* matching device: -O2 schedules the two key lookups around the transform calls. */
void func_003AAE70(Transform *out, Animation *a, Keys *ka, Animation *b, Keys *kb, s32 mode,
                   f32 ta, f32 tb, f32 blend)
{
    Transform first, second;
    /* matching device: preserve the two 16-byte slots and the intervening 64-bit copy. */
    volatile union { KeyPair value; s128 slot; } keys, tmp;
    s32 haveA, haveB;

    tmp.value.p[0] = func_003AC068(ka, a->times, ta);
    tmp.value.p[1] = func_003AC068(kb, b->times, tb);
    keys.value = tmp.value;
    haveA = func_003ABF68(keys.value.p[0], &first, mode, a, ta);
    haveB = func_003ABF68(keys.value.p[1], &second, mode, b, tb);
    if (haveA) {
        if (haveB)
            func_003AB7A8(out, &first, &second, blend);
        else
            *out = first;
    } else if (haveB) {
        *out = second;
    }
}
