#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

f32 func_001044B8(void *, s32);
typedef struct { s128 dir, pos; f32 range; s128 color; s64 id; } M5;
void func_00108C44(void *, u128, s32, M5, f32);
void *func_001652A8(u16 *);
void Entity_kill(void *);
extern s128 D_006BE220;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
void func_0029023C(void *, v4sf, v4sf, s32, s32, s32);

static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }

void boss_ElectricBall_doUpdate(u8 *arg0)
{
    M5 m;
    u8 check[0x30] __attribute__((aligned(16)));
    m.range = 20.0f;
    m.id = M2C_FIELD(arg0, s64 *, 0x138);
    m.pos = M2C_FIELD(arg0, s128 *, 0xF0);
#ifdef VERSION_SCPS_15096
    m.dir = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
#else
    m.dir = M2C_FIELD(arg0, s128 *, 0x100);
#endif
    m.color = D_006BE220;
    func_00108C44(arg0 + 0x140, m.pos, M2C_FIELD(arg0, s32 *, 0x130), m, M2C_FIELD(arg0, f32 *, 0x128));
    void *target = func_001652A8((u16 *)(arg0 + 0x12C));
    s128 q = M2C_FIELD(arg0, s128 *, 0xF0);
    M2C_FIELD(target, s128 *, 0x30) = EE_pcpyld(EE_prot3w(EE_ppacw(1.0f, q)), q);
    v4sf delta = M2C_FIELD(arg0, v4sf *, 0x100);
    delta = __builtin_mips5900_vmulf(15, delta, M2C_FIELD(arg0, f32 *, 0x124), delta);
    delta = __builtin_mips5900_vmulf(15, delta, M2C_FIELD(arg0, f32 *, 0x120), delta);
    v4sf pos = M2C_FIELD(arg0, v4sf *, 0xF0);
    v4sf end = __builtin_mips5900_vadd(15, pos, delta, pos);
    M2C_FIELD(arg0, v4sf *, 0xF0) = end;
    func_0029023C(check, pos, end, 0, 0, 0);
    if (check[0x2C])
        Entity_kill(arg0);
    else if (func_001044B8(arg0, 1) >= 20.0f)
        Entity_kill(arg0);
}
