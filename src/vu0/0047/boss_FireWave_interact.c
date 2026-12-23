#include "common.h"
#include "m2c_macros.h"
void *func_00105998();
void func_0010CD14();
void func_0010D080();
void Entity_kill();
s32 isPlayer();
void func_0028565C(void *, s128, s128, f32, void *, M2C_UNK);
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
void func_0044BE94();
f32 func_004748AC(s128, s128);
extern M2C_UNK D_006BEAA8;
extern M2C_UNK D_006BF7B0;

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define MULT(v,k) ((s128)__builtin_mips5900_vmulf(15, (v4sf)(v), (k), (v4sf)(v)))
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
/* matching device: EE square root latency and a memory clobber for the following radius load. */
static inline f32 EE_sqrtt(f32 x) { f32 r; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x) : "memory"); return r; }
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

/* matching device: reduce the packed name comparison to a scalar. */
static inline int Equal(s128 lhs, s128 rhs) {
    v4si eq = __builtin_mips5900_pceqw((v4si)lhs, (v4si)rhs);
    int r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

/* matching device: pack float pairs in the EE vector lanes. */
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

void boss_FireWave_interact(void *arg0) {
    u8 sp[0x80] __attribute__((aligned(16)));
    f32 radius;
    s128 start;
    s128 position;
    s128 delta;
    s128 end;
    s32 i;
    s32 equal;
    s32 tooFar;
    void *target;
    void *candidate;

    if (M2C_FIELD(arg0, u8 *, 0x158) != 0) {
        Entity_kill(arg0);
    } else {
        position = M2C_FIELD(arg0, s128 *, 0xF0);
        end = M2C_FIELD(arg0, s128 *, 0x130);
        delta = EE_vsub_xyzw(position, EE_qmtc2_ni(end));
        start = EE_qmfc2_ni(EE_vsub_xyzw(EE_vadd_xyzw(position, EE_qmtc2_ni(MakeVector(0.0f, 5.0f, 0.0f, 0.0f))), MULT(M2C_FIELD(arg0, s128 *, 0x100), 5.0f)));
        f32 dist = EE_sqrtt(func_004748AC(delta, delta));
        radius = M2C_FIELD(arg0, f32 *, 0x144);
        tooFar = radius < dist;
        if (tooFar & 0xFF) {
            end = EE_qmfc2_ni(EE_vsub_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xF0), MULT(M2C_FIELD(arg0, s128 *, 0x100), radius)));
        }
        func_0028565C(sp, start, end, 4.0f, arg0, 4);
        if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
            i = 0;
            do {
                candidate = *(void **)((i * 8) + M2C_FIELD(sp, s32 *, 0x0));
                if (isPlayer(candidate) != 0) {
                    func_00105998((sp + 0x10), &D_006BF7B0, M2C_FIELD(arg0, s128 *, 0x100), M2C_FIELD(arg0, s128 *, 0xF0), M2C_FIELD(arg0, s64 *, 0x150));
                    if ((M2C_FIELD(M2C_FIELD(candidate, void **, 0), s32 (**)(void *, void *, M2C_UNK, void *), 0x18)(candidate, arg0, 0, (sp + 0x10)) ^ 1) == 0) {
                        target = arg0 + 0x320;
                        func_0010D080(target, M2C_FIELD(candidate, s128 *, 0x30));
                        func_0010CD14(target);
                        M2C_FIELD(arg0, _Bool *, 0x158) = 1U;
                    }
                } else {
                    *(Name *)((sp + 0x60)) = Octaword_fromText((const char *)&D_006BEAA8);
                    equal = 0;
                    if (Equal((s128) M2C_FIELD(candidate, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x60)) != 0) {
                        equal = Equal((s128) M2C_FIELD(candidate, s128 *, 0x20), M2C_FIELD(sp, s128 *, 0x70)) != 0;
                    }
                    if ((equal ^ 1) != 0) {
                        func_00105998((sp + 0x10), &D_006BF7B0, M2C_FIELD(arg0, s128 *, 0x100), M2C_FIELD(arg0, s128 *, 0xF0), M2C_FIELD(arg0, s64 *, 0x150));
                        M2C_FIELD(M2C_FIELD(candidate, void **, 0), s32 (**)(void *, void *, M2C_UNK, void *), 0x18)(candidate, arg0, 0, (sp + 0x10));
                    }
                }
                i += 1;
            } while (i < M2C_FIELD(sp, s32 *, 0x4));
        }
        func_0044BE94(sp);
    }
}
