/* matching device: -mvu0-use-vf1-vf31 and -fno-regmove retain the direction in vf3. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s128 func_001066C0(s128, s128, f32);
s128 func_00108830(void);
typedef struct { s128 a, b; } Name;
void *entities_find_0020B130(const Name *);
Name Octaword_fromText(const char *);
extern const char D_006C0100[];

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_pextlw(x, y) __extension__ ({ s128 _out; __asm__("pextlw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })
static inline s128 EE_vadd_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

static inline s128 EE_vaddy_xyw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x);
}

static inline s128 EE_vaddz_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x);
}

static inline s128 EE_vmul_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmul(15, x, y, x);
}

static inline s128 EE_vmulq_xyzw(s128 a, s128 b) {
    /* matching device: read the one in the architectural W lane. */
    register v4sf vz asm("vf0");
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmulf(15, x, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, y, 1)), x);
}
/* matching device: place the scalar bits in the low word for a broadcast or pack. */
#define ScalarLane(x) __extension__ ({ s128 _lane; __asm__("" : "=r"(_lane) : "0"(x)); _lane; })

void func_0047D9E0(void *self) {
    struct { Name target, key; } frame;
    /* matching device: preserve the sum in s0 across the register transfers. */
    register s128 sum asm("s0");
    s128 direction;
    s128 square;
    s128 pair;
    s128 flat;

    frame.key = Octaword_fromText(D_006C0100);
    if (entities_find_0020B130(&frame.key) != NULL) {
        sum = func_00108830();
        frame.target = Octaword_fromText(D_006C0100);
        sum = EE_vadd_xyzw(sum, M2C_FIELD(entities_find_0020B130(&frame.target), s128 *, 0x30));
        /* matching device: retain the vector sum before scaling. */
        __asm__("" : "+r"(sum));
        s32 halfBits = 0x3F000000;

        /* matching device: load the origin in vf2 before the half scale. */
        register v4sf origin asm("vf2") = M2C_FIELD(self, v4sf *, 0x7B0);
        asm("" : "+j"(origin));
        v4sf half = (v4sf)ScalarLane(halfBits);
        /* matching device: hold both vectors through the broadcast in vf3. */
        register v4sf dir asm("vf3") = (v4sf)sum;
        asm("" : "+j"(dir), "+j"(origin));
        dir = __builtin_mips5900_vmulbc(15, dir, half, 1, dir);
        dir = __builtin_mips5900_vsub(15, dir, origin, dir);
        /* matching device: preserve the origin until the direction is ready. */
        asm("" : "+j"(dir) : "j"(origin));
        direction = (s128)dir;
        flat = m2c_ee_pcpyld(m2c_ee_pcpyud(direction, direction), EE_pextlw(0, direction));
        square = EE_vmul_xyzw(flat, flat);
        pair = EE_vaddy_xyw(square, square);
        M2C_FIELD(self, s128 *, 0x130) = func_001066C0(
            M2C_FIELD(self, s128 *, 0x130), EE_vmulq_xyzw(flat, EE_vaddz_xyzw(pair, pair)), 0.8f);
    }
}
