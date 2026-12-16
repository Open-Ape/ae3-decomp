#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_0028552C(void *, s128, void *, u8, f32);
void func_00441F40(void *);
void func_0044BE94(void *);
extern s128 D_006DEB30;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }

/* matching device: pack the offset lanes with m2c_ee_vec4_bits. */
void func_004D45D8(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s128 temp_vf2;
    s32 (*temp_v0)(void **, s128, s128 *);
    s32 var_s1;
    void **temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x90) <= 0) {
        if (M2C_FIELD(arg0, s32 *, 0x98) <= 0) {
            if (M2C_FIELD(arg0, s32 *, 0x38) != 0) {
                if (M2C_FIELD(arg0, u8 *, 0x12B) != 0) {
                    func_0028552C(sp, EE_qmfc2_ni(EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0xA0), EE_qmtc2_ni(m2c_ee_vec4_bits(0.0f, 2.0f, 0.0f, 0.0f)))), 0, 2, M2C_FIELD(arg0, f32 *, 0x15C));
                    var_s1 = 0;
                    if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
                        do {
                            func_00441F40((sp + 0x10));
                            temp_a0 = *(void ***)((var_s1 * 8) + M2C_FIELD(sp, u8 **, 0x0));
                            temp_v0 = M2C_FIELD(*temp_a0, s32 (**)(void **, s128, s128 *), 0xC);
                            var_s1 += 1;
                            if (temp_v0(temp_a0, D_006DEB30, (s128 *)(sp + 0x10)) & 0xFF) {
                                temp_vf2 = M2C_FIELD(arg0, s128 *, 0xA0);
                                M2C_FIELD(arg0, s128 *, 0xA0) = EE_vmaddw_xyzw(EE_vmaddaz_xyzw(EE_vmadday_xyzw(EE_vmulax_xyzw(M2C_FIELD(sp, s128 *, 0x10), temp_vf2), M2C_FIELD(sp, s128 *, 0x20), temp_vf2), M2C_FIELD(sp, s128 *, 0x30), temp_vf2), M2C_FIELD(sp, s128 *, 0x40), temp_vf2);
                            }
                        } while (var_s1 < M2C_FIELD(sp, s32 *, 0x4));
                    }
                    func_0044BE94(sp);
                }
            }
        }
    }
}
