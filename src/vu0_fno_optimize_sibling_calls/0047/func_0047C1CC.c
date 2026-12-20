/* matching device: -mvu0-use-vf1-vf31 allows vector temporaries in the VU registers. Use -fno-optimize-sibling-calls to retain the epilogue. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8();
void func_00104470();
f32 func_001044B8();
void func_00108148();
s32 func_0047C514();

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: combine the low doublewords directly. */
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: combine the high doublewords directly. */
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: pextlw has no builtin that takes a scalar word */
#define EE_pextlw(a,b) __extension__ ({ s128 r; __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
/* matching device: subtract four lanes in VU registers. */
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void func_0047C1CC(void *arg0) {
    s32 var_t6;

    var_t6 = -1;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    switch (var_t6) {                               /* irregular */
    case 0: {
        void *member = arg0 + 0x2040;
        f32 time = M2C_FIELD(arg0, f32 *, 0x344);
        s128 pos = M2C_FIELD(arg0, s128 *, 0xF0);
        s128 target;
        v4sf delta;
        M2C_FIELD(arg0, s128 *, 0x2050) = pos;
        M2C_FIELD(arg0, f32 *, 0x2060) = time;
        /* the height is a float field; read as an int it would share a register with the pextlw result */
        target = EE_pcpyld(EE_pcpyud(pos, pos), EE_pextlw(M2C_FIELD(arg0, f32 *, 0x304), pos));
        M2C_FIELD(arg0, s32 *, 0x2F0) = 2;
        M2C_FIELD(arg0, s128 *, 0x2070) = target;

        delta = (v4sf)EE_vsub_xyzw(target, pos);
        M2C_FIELD(arg0, s128 *, 0x2080) = (s128)__builtin_mips5900_vmulf(15, delta, 1.0f / time, delta);

        func_00104470(arg0, 1);
        func_00108148(member); }
        break;
    case 2:
        M2C_FIELD(arg0, _Bool *, 0x1D8) = 0;
        func_001043E8(arg0, func_0047C514(arg0), 1);
        break;
    case 1:
        func_00108148(arg0 + 0x2040);
        M2C_FIELD(arg0, s128 *, 0xF0) = (s128) M2C_FIELD(arg0, s128 *, 0x2050);
        if (M2C_FIELD(arg0, f32 *, 0x344) < func_001044B8(arg0, 1)) {
            func_00104470(arg0, 1);
        }
        break;
    }
}
