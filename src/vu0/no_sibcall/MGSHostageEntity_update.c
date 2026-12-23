/* matching device: -fno-optimize-sibling-calls keeps the final call in the frame. */
#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

void Entity_kill(void *);
void func_002782E0(void *);
v4si func_002EA5F4(void);
s32 func_003BAF48(s32);
f32 func_004748AC(v4sf, v4sf);
extern void *D_0064943C;

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b);
}

static inline s128 EE_prot3w(s128 a)
{
    return (s128)__builtin_mips5900_prot3w((v4si)a);
}

static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y);
}

static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y);
}

static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y);
}

static inline s128 EE_vmulax_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x);
}

static inline s32 EE_wordx(s128 a)
{
    s32 r;
    /* matching device: extract the low vector word. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(a));
    return r;
}

void MGSHostageEntity_update(void *self) {
    s128 lanes;
    v4sf delta;
    s128 point;
    s32 inside;
    s32 far;
    void *matrix;

    func_002782E0(M2C_FIELD(self, void **, 0x114));
    if (!((M2C_FIELD(self, u8 *, 0x118) ^ 1) & 1 & 0xFF)) {
        v4sf origin = (v4sf)func_002EA5F4();
        /* matching device: transfer the origin before loading the local vector. */
        __asm__("" : "+j"(origin) : : "memory");
        v4sf position = M2C_FIELD(self, v4sf *, 0x30);
        delta = __builtin_mips5900_vsub(15, position, origin, position);

        f32 distance = func_004748AC(delta, delta);
        far = 1;

        if (!(M2C_FIELD(self, f32 *, 0x110) < distance)) {
            far = 0;
        }
        if (far & 0xFF) {
            matrix = (void *)func_003BAF48(M2C_FIELD(D_0064943C, s32 *, 4));
            point = M2C_FIELD(self, s128 *, 0xE0);
            inside = 1;
            lanes = EE_pcpyud(EE_vmaddw_xyzw(
                EE_vmaddaz_xyzw(
                    EE_vmadday_xyzw(
                        EE_vmulax_xyzw((s128) M2C_FIELD(matrix, s128 *, 0), point),
                        (s128) M2C_FIELD(matrix, s128 *, 0x10), point),
                    (s128) M2C_FIELD(matrix, s128 *, 0x20), point),
                (s128) M2C_FIELD(matrix, s128 *, 0x30), point), 0);
            /* matching device: place the first comparison operand in f0. */
            register f32 x asm("$f0") = WordFloat(EE_wordx(lanes));
            /* matching device: apply the lane constraint before reading the next word. */
            asm("" : "+f"(x));
            if (!(x <= WordFloat(EE_wordx(EE_prot3w(lanes))))) {
                inside = 0;
            }
            if (inside & 0xFF) {
                Entity_kill(self);
            }
        }
    }
}
