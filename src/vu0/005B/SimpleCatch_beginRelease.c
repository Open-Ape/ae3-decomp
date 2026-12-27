#include "common.h"
#include "m2c_macros.h"
#include "random_range.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: the VU constant vector supplies a unit w. */
register Vec unit asm("vf0");

void **playerCamera_findInterface(void);
typedef void (*Notify)(void **, s32, s128, f32);

static inline Vec SetY(Words v, f32 y)
{
    Words lo;
    Pair hi;
    /* matching device: write just the y lane. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Chooses a release distance of 40 to 70 units and turns the camera toward the target if the view differs by more than
 * 60 degrees. */
void SimpleCatch_beginRelease(void *p)
{
    void *owner = M2C_FIELD(p, void **, 0x20);
    void *list = M2C_FIELD(owner, void **, 0x40C);
    void *entry = M2C_FIELD(list, void ***, 4)[M2C_FIELD(list, s32 *, 0x1C)];
    if (entry) {
        Words v = M2C_FIELD(owner, Words *, 0x20);
        f32 y = M2C_FIELD(owner, f32 *, 0x5C);
        Vec center = SetY(v, y);
        Vec target = M2C_FIELD(entry, Vec *, 0x10);
        Vec delta = __builtin_mips5900_vsub(15, target, center, center);
        Vec dir = SetY((Words)delta, 0.0f);
        Vec len = __builtin_mips5900_vmul(15, dir, dir, dir);
        len = __builtin_mips5900_vaddbc(11, len, len, 2, len);
        len = __builtin_mips5900_vaddbc(15, len, len, 4, len);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, len, 1));
        dir = __builtin_mips5900_vmulf(15, dir, inv, dir);
        void **receiver = playerCamera_findInterface();
        M2C_FIELD(*receiver, Notify *, 0xC)(receiver, 1, (s128)dir, 1.0471973f);
    }
    M2C_FIELD(p, f32 *, 0x60) = randomRange(40.0f, 70.0f);
}
