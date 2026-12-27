/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

void SceneCamera_setSize(void *, int, int);
void SceneCamera_lookAt(void *, u128, u128, u128, f32);
void SceneCamera_setAngle(void *, f32);
void SceneCamera_update(void *);
void SceneCamera_setHeightRatio(void *, f32);
void SceneCamera_setWide(void *, int);
extern Vec D_00734250;

/* Configures the 256 by 256 subcamera with negative Y as up, a 30-degree angle and a height ratio of 1.5. */
s32 enemy_MonkeyRobotViewSource_setCamera(void *self, void *camera)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    SceneCamera_setSize(camera, 256, 256);
    Vec up;
    up = __builtin_mips5900_vsub(13, z, z, up);
    up = __builtin_mips5900_vaddbc(2, z, z, 8, up);
    Vec down = Sub(Sub(z, z), up);
    Vec target = Add(D_00734250, (Vec)Pack(0, 4, 0, 1));
    Vec eye = Add(target, (Vec)Pack(0, 0, 10, 1));
    SceneCamera_lookAt(camera, (u128)eye, (u128)target, (u128)down, 0.0f);
    SceneCamera_setAngle(camera, 30.0f);
    SceneCamera_setHeightRatio(camera, 1.5f);
    SceneCamera_setWide(camera, 0);
    SceneCamera_update(camera);
    return 1;
}
