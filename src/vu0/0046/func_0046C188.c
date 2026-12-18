/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"
#include "m2c_macros.h"

void func_0029023C(void *, s128, s128, void *, s32, s32);

static inline s32 FloatWord(f32 x) { union { s32 i; f32 f; } u; u.f = x; return u.i; }
static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: rotate vector bytes using SA */
static inline s128 EE_qfsrv(s128 b, s32 shift) { s128 r; __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(r) : "r"(shift), "r"(b)); return r; }
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vmulx_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }

/* matching device: place the scalar bits in the low word for a broadcast or pack. */
#define ScalarLane(x) __extension__ ({ s128 _lane; __asm__("" : "=r"(_lane) : "0"(x)); _lane; })

void func_0046C188(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    s128 temp_a1;
    s128 temp_a2;
    s128 temp_vf1;
    s128 temp_vf1_2;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x154) + (M2C_FIELD(arg0, f32 *, 0x158) * M2C_FIELD(arg0, f32 *, 0x120));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x5C0);
    M2C_FIELD(arg0, f32 *, 0x154) = temp_f1;
    if (temp_f2 < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x154) = temp_f2;
    }
    temp_vf1 = M2C_FIELD(arg0, s128 *, 0x130);
    temp_a1 = EE_qmfc2_ni(temp_vf1);
    temp_vf1_2 = EE_vadd_xyzw(temp_vf1, EE_vmulx_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x100), ScalarLane(FloatWord( M2C_FIELD(arg0, f32 *, 0x154)))));
    M2C_FIELD(arg0, s128 *, 0x140) = temp_vf1_2;
    temp_a2 = EE_qmfc2_ni(temp_vf1_2);
    func_0029023C((sp + 0x0), temp_a1, temp_a2, arg0, 0, 0);
    /* matching device: separate the two operations for scheduling. */
    __asm__ volatile("");
    if (M2C_FIELD(sp, u8 *, 0x2C) != 0) {
        M2C_FIELD(sp, s128 * *, 0x30) = (s128 *)(sp + 0x40);
        M2C_FIELD(sp, s32 *, 0x34) = 3;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x154) * WordFloat( EE_wordx(EE_qfsrv(M2C_FIELD(sp, s128 *, 0x0), 0xC)));
        s128 lane;
        /* matching device: keep the broadcast separate from the two vector inputs. */
        register v4sf vf asm("vf3");
        /* matching device: save the hit vector before transferring the scaled distance. */
        asm("sq %2,%1\n\tmfc1 %0,%3" : "=&r"(lane), "=m"(M2C_FIELD(sp, s128 *, 0x40))
            : "r"(M2C_FIELD(sp, s128 *, 0x0)), "f"(temp_f0));
        /* matching device: write the scalar before broadcasting it to VU0. */
        asm("swc1 %2,%0\n\tqmtc2 %3,%1" : "=m"(M2C_FIELD(arg0, f32 *, 0x154)), "=j"(vf)
            : "f"(temp_f0), "r"(lane));
        M2C_FIELD(arg0, s128 *, 0x140) = EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x130), EE_vmulx_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x100), (s128)vf));
    }
}
