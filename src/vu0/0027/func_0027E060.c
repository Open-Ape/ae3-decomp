#include "common.h"
#include "m2c_macros.h"
/* matching device: use the shared EE packed comparison for the six keys. */
#include "mmi.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_ppacw(x, y) __extension__ ({ s128 _out; __asm__("ppacw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15, (v4sf)a, (v4sf)b, (v4sf)a); }

extern s128 D_006EDA20;
extern s128 D_006EDA30;
extern s128 D_006EDA40;
extern s128 D_006EDA50;
extern s128 D_006EDA60;
extern s128 D_006EDA70;

/* matching device: extract a vector low word. */
static inline f32 LaneX(s128 v) { f32 w; __asm__("sll %0,%1,0" : "=r"(w) : "r"(v)); return w; }

/* matching device: place the scalar bits in the low word for a broadcast or pack. */
#define ScalarLane(x) __extension__ ({ s128 _lane; __asm__("" : "=r"(_lane) : "0"(x)); _lane; })

void func_0027E060(void *self, s128 key, s128 value) {
    s128 divisor;
    s128 vector = value;

    if (EQ128(key, (s128) D_006EDA20) != 0) {
        M2C_FIELD(self, s32 *, 0x70) = (s32) LaneX(value);
        return;
    }
    if (EQ128(key, (s128) D_006EDA30) != 0) {
        divisor = M2C_FIELD(self, s128 *, 0x40);
        f32 x = 1.0f / LaneX(divisor);
        f32 y = 1.0f / LaneX(EE_prot3w(divisor));
        f32 z = 1.0f / LaneX(EE_pcpyud(divisor, 0));
        s128 scale = EE_ppacw(EE_ppacw(0.0f, z), EE_ppacw(ScalarLane(y), ScalarLane(x)));

        M2C_FIELD(self, s128 *, 0x20) = EE_vmul_xyzw(scale, vector);
        return;
    }
    if (EQ128(key, D_006EDA40)) {
        M2C_FIELD(self, s128 *, 0x30) = value;
        return;
    }
    if (EQ128(key, D_006EDA50)) {
        M2C_FIELD(self, s128 *, 0x50) = value;
        return;
    }
    if (EQ128(key, D_006EDA60)) {
        M2C_FIELD(self, s128 *, 0x60) = value;
        return;
    }
    if (EQ128(key, D_006EDA70)) {
        M2C_FIELD(self, s128 *, 0x40) = value;
    }
}
