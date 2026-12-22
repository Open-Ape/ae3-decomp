/* matching device: -mvu0-use-vf1-vf31 for the vector sums. */
#include "common.h"
#include "m2c_macros.h"
void func_0010A474();
void func_0010ACF0(void *, f32);
void func_0010B244();
void func_0010D080();
void func_0010D098(void *, f32);
M2C_UNK func_0010E974();
s32 func_0010F56C();
M2C_UNK func_002464D0();
void func_00278550();
M2C_UNK func_004459D4();
M2C_UNK func_00445DB8();
M2C_UNK func_0044616C();
M2C_UNK func_0044647C();
M2C_UNK func_00446788();
M2C_UNK func_00446944();
M2C_UNK func_00446BE4();
M2C_UNK func_00446F18();
M2C_UNK func_00447138();
M2C_UNK func_00447240();
M2C_UNK func_004474C8();
M2C_UNK func_004476BC();
M2C_UNK func_00447870();
M2C_UNK func_00447C6C();
M2C_UNK func_00447EDC();
void func_00448A20();
extern M2C_UNK D_006B9128;
extern M2C_UNK D_006B9140;
extern M2C_UNK D_006B9158;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: add four lanes in VU registers. */
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
/* matching device: subtract four lanes in VU registers. */
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

#define MULT(v,k) ((s128)__builtin_mips5900_vmulf(15, (v4sf)(v), (k), (v4sf)(v)))

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

void func_00444B3C(void *arg0) {
    u8 sp[0xC0] __attribute__((aligned(16)));
    s128 temp_vf1;
    s128 temp_vf3;
    s128 temp_vf4;
    s128 temp_vf4_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 var_t7;
    u32 temp_t6;
    void *temp_s0;
    void *temp_s1;

    if (M2C_FIELD(arg0, s32 *, AT(0xF0)) != 0) {
#ifdef VERSION_SCPS_15096
        func_0010A474(arg0 + AT(0x1CE0), arg0 + 0x12C);
        func_0010B244(arg0 + AT(0x2074), arg0 + 0x128);
#else
        func_0010A474(arg0 + AT(0x1CE0), arg0 + 8);
        func_0010B244(arg0 + AT(0x2074), arg0 + 4);
#endif
        var_t7 = 1;
        if (!(M2C_FIELD(arg0, f32 *, AT(0x80)) > 0.0f)) {
            var_t7 = 0;
        }
        if (!(var_t7 & 0xFF)) {
            temp_a0 = M2C_FIELD(arg0, s32 *, AT(0x210));
            if (temp_a0 != 0) {
                func_0010E974(temp_a0);
            }
            temp_a0_2 = M2C_FIELD(arg0, s32 *, AT(0x214));
            if (temp_a0_2 != 0) {
                func_0010E974(temp_a0_2);
            }
        }
        temp_a0_3 = M2C_FIELD(arg0, s32 *, AT(0xF0));
        if ((temp_a0_3 != 0) && (M2C_FIELD(arg0, u32 *, AT(0x68)) != 0x10)) {
            func_00278550(temp_a0_3);
        }
        temp_vf4 = M2C_FIELD(arg0, s128 *, AT(0x160));
        temp_vf1 = EE_vadd_xyzw(M2C_FIELD(arg0, s128 *, AT(0x140)), M2C_FIELD(arg0, s128 *, AT(0x150)));
        temp_vf3 = MULT(temp_vf4, M2C_FIELD(arg0, f32 *, AT(0x130)));
        temp_vf4_2 = EE_vsub_xyzw(temp_vf4, MULT(temp_vf3, 0.5f));
        M2C_FIELD(arg0, s128 *, AT(0x100)) = EE_vadd_xyzw(EE_vadd_xyzw(temp_vf1, temp_vf4), M2C_FIELD(arg0, s128 *, AT(0x170)));
        M2C_FIELD(arg0, s128 *, AT(0x160)) = temp_vf4_2;
        M2C_FIELD(arg0, _Bool *, AT(0x2158)) = 0;
        temp_t6 = M2C_FIELD(arg0, u32 *, AT(0x68));
        switch (temp_t6) {
        case 0: /* the jump table starts at 0 */
            break;
        case 1:
            func_004459D4(arg0);
            break;
        case 2:
            func_00446788(arg0);
            break;
        case 3:
            func_00445DB8(arg0);
            break;
        case 4:
            func_0044616C(arg0);
            break;
        case 5:
            func_0044647C(arg0);
            break;
        case 6:
            func_004474C8(arg0);
            break;
        case 7:
            func_004476BC(arg0);
            break;
        case 8:
            func_00447870(arg0);
            break;
        case 10:
            func_00446944(arg0);
            break;
        case 11:
            func_00446BE4(arg0);
            break;
        case 12:
            func_00446F18(arg0);
            break;
        case 14:
            func_00447138(arg0);
            break;
        case 15:
            func_00447240(arg0);
            break;
        case 16:
            func_00447C6C(arg0);
            break;
        case 17:
            func_00447EDC(arg0);
            break;
        case 18:
            func_00448A20(arg0);
            break;
        }
        if (M2C_FIELD(arg0, s32 *, AT(0xF0)) != 0) {
            if (M2C_FIELD(arg0, u8 *, AT(0x2190)) == 1) {
                M2C_FIELD(arg0, f32 *, AT(0x2184)) = (f32) (M2C_FIELD(arg0, f32 *, AT(0x2184)) + M2C_FIELD(arg0, f32 *, AT(0x130)));
            }
            func_0010F56C(sp, M2C_FIELD(arg0, s32 *, AT(0x214)), &D_006B9128);
            temp_s0 = arg0 + AT(0x730);
            func_0010F56C((sp + 0x40), M2C_FIELD(arg0, s32 *, AT(0x214)), &D_006B9140);
            temp_s1 = arg0 + AT(0x810);
            func_0010D080(arg0 + AT(0x570), M2C_FIELD(sp, s128 *, 0x30));
            func_0010D080(arg0 + AT(0x650), M2C_FIELD(sp, s128 *, 0x70));
            func_0010F56C((sp + 0x80), M2C_FIELD(arg0, s32 *, AT(0x214)), &D_006B9158);
            func_0010D080(temp_s0, M2C_FIELD(sp, s128 *, 0xB0));
            func_0010D080(temp_s1, M2C_FIELD(sp, s128 *, 0xB0));
            func_0010D080(arg0 + AT(0xD50), M2C_FIELD(sp, s128 *, 0xB0));
            func_0010D098(temp_s0, M2C_FIELD(arg0, f32 *, AT(0x1BC4)));
            func_0010D098(temp_s1, M2C_FIELD(arg0, f32 *, AT(0x1BD8)));
            func_002464D0(arg0 + AT(0x1CA0));
            f32 num = M2C_FIELD(arg0, f32 *, AT(0x1C84));
            f32 den = M2C_FIELD(arg0, f32 *, AT(0x1C8C));
            func_0010ACF0(arg0 + AT(0x2B0), num / den);
        }
    }
}
