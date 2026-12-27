/* sound_getDirectionAngle: signed angle (degrees) between (camera target - camera) and (pos - reference point): both
   directions are normalized on VU0 and turned into an angle by sound_angleOfXZ(x, z); the difference is wrapped to
   [-PI, PI) with a truncating fmod and returned as (s32)(angle * 57.29578).
   The truncation stays in an FPR (cvt.w.s; cvt.s.w), written as an asm helper. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

extern void *D_006981A8;
extern void *D_0064943C;
s32 SoundConfig_isMonaural(void *a);
s32 SoundConfig_getListener(void *a);
v4sf SoundConfig_getPlayerPosition(void *a);
v4sf *SceneCamera_getTarget(void *a);
v4sf *SceneCamera_getPosition(void *a);
f32 sound_angleOfXZ(f32 x, f32 z);

static inline f32 GetX(v4sf v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }
static inline f32 GetZ(v4sf v)
{
    v2di t = __builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0);
    f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(t)); return f;
}

static inline v4sf Normalize(v4sf v)
{
    register v4sf z asm("vf0");
    v4sf t;
    f32 q;
    t = __builtin_mips5900_vmul(15, v, v, t);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    q = __builtin_mips5900_vrsqrt(z, 8, t, 1);
    q = __builtin_mips5900_vwaitq(q);
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline f32 Angle(v4sf d)
{
    d = Normalize(d);
    return sound_angleOfXZ(GetX(d), GetZ(d));
}

static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x)); /* matching device: asm helper */
    return r;
}

static inline f32 ModF(f32 a, f32 b)
{
    return a - Trunc(a / b) * b;
}

static inline f32 WrapAngle(f32 a)
{
    if (a < 0.0f) {
        a -= 3.1415927f;
        a = ModF(a, 6.2831855f);
        a += 3.1415927f;
    } else {
        a += 3.1415927f;
        a = ModF(a, 6.2831855f);
        a -= 3.1415927f;
    }
    return a;
}

s32 sound_getDirectionAngle(v4sf pos)
{
    v4sf a, b, c;
    f32 base, diff;
    s32 r;

    if (!SoundConfig_isMonaural(D_006981A8)) {
        a = *SceneCamera_getTarget(D_0064943C);
        b = *SceneCamera_getPosition(D_0064943C);
        base = Angle(__builtin_mips5900_vsub(15, a, b, a));
        if (!SoundConfig_getListener(D_006981A8))
            c = *SceneCamera_getPosition(D_0064943C);
        else
            c = SoundConfig_getPlayerPosition(D_006981A8);
        diff = Angle(__builtin_mips5900_vsub(15, pos, c, pos)) - base;
        if (diff < 0.0f) {
            diff -= 3.1415927f;
            diff = ModF(diff, 6.2831855f);
            diff += 3.1415927f;
            r = diff * 57.295776f;
        } else {
            diff += 3.1415927f;
            diff = ModF(diff, 6.2831855f);
            diff -= 3.1415927f;
            r = diff * 57.295776f;
        }
    } else {
        r = 0;
    }
    __asm__("" : "+r"(r) : : "$2"); /* matching device: keeps the result out of $v0 */
    return r;
}
