/* matching device: disable strict aliasing for the two indexed input arrays. */
#include "common.h"

typedef struct {
    u8 pad[0x14];
    u16 count;
    u8 pad16[6];
    u8 *tracks;
    u8 pad20[4];
    f32 *times;
} Animation;

typedef struct { u128 rows[3]; } Transform;

u16 *func_003AC068(void *, f32 *, f32);
s32 func_003ABF68(u16 *, Transform *, s32, Animation *, f32);
void func_003AB7A8(Transform *, Transform *, Transform *, f32);

void func_003AB6B8(Animation *anim, Transform *dest, f32 *times, f32 *weights, s32 mode)
{
    Transform value;
    s32 count = anim->count;
    s32 i;
    for (i = 0; i < count; i++) {
        u16 *keys = func_003AC068(anim->tracks + i * 12, anim->times, times[i]);
        if (func_003ABF68(keys, &value, mode, anim, times[i]))
            func_003AB7A8(dest + i, dest + i, &value, weights[i]);
    }
}
