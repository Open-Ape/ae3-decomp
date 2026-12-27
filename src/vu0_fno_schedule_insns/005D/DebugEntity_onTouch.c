/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/DebugEntity.h"
void *Model_getShapes(char *);
s32 SensorSet_getName(s32 ***, int);
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
extern M2C_UNK D_00717C78;
extern M2C_UNK D_00717D80;
extern M2C_UNK D_00717D90;
extern M2C_UNK D_00717D98;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
void DebugEntity_onTouch(DebugEntity *self, s8 arg1, s32 arg2, s32 arg3) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_t5;
    s8 var_t5_2;
    s8 var_t5_3;
    s32 var_t5_4;
    u8 *temp_s1;

    self->touched = 1;
    *(Name *)(sp) = Octaword_fromText((const char *)&D_00717C78);
    var_t5 = 0;
    if (sameName(*(s128 *)&self->settings.type, M2C_FIELD(sp, s128 *, 0x0))) {
        var_t5 = sameName(*(s128 *)((u8 *)&self->settings.type + 16), M2C_FIELD(sp, s128 *, 0x10)) != 0;
    }
    if (!(var_t5 & 0xFF)) {
        temp_s1 = (u8 *)SensorSet_getName(Model_getShapes((char *)self->model), arg3);
        *(Name *)(sp) = Octaword_fromText((const char *)&D_00717D80);
        var_t5_2 = 0;
        if (sameName(M2C_FIELD(temp_s1, s128 *, 0), M2C_FIELD(sp, s128 *, 0x0))) {
            var_t5_2 = sameName(M2C_FIELD(temp_s1, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x10)) != 0;
        }
        if (var_t5_2 & 0xFF) {
            self->plays = 1;
        }
        *(Name *)(sp) = Octaword_fromText((const char *)&D_00717D90);
        var_t5_3 = 0;
        if (sameName(M2C_FIELD(temp_s1, s128 *, 0), M2C_FIELD(sp, s128 *, 0x0))) {
            var_t5_3 = sameName(M2C_FIELD(temp_s1, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x10)) != 0;
        }
        if (var_t5_3 & 0xFF) {
            f32 zero = 0;
            f32 shift = 0.1f;
            s128 hi = EE_ppacw(zero, zero);
            s128 lo = EE_ppacw(shift, zero);
            self->transform.position = EE_vadd_xyzw(
                self->transform.position, EE_qmtc2_ni(EE_ppacw(hi, lo)));
        }
        *(Name *)(sp) = Octaword_fromText((const char *)&D_00717D98);
        {
            /* matching device: stage the value before releasing t5. */
            register __typeof__(var_t5_4) staged asm("t5") = 0;
            /* matching device: keep the comparison seed in t5 until the next key load. */
            __asm__("" : "+r"(staged));
            var_t5_4 = staged;
        }
        if (sameName(M2C_FIELD(temp_s1, s128 *, 0), M2C_FIELD(sp, s128 *, 0x0))) {
            var_t5_4 = sameName(M2C_FIELD(temp_s1, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x10)) != 0;
        }
        if (var_t5_4 & 0xFF) {
            f32 zero = 0;
            f32 shift = -0.1f;
            s128 hi = EE_ppacw(zero, zero);
            s128 lo = EE_ppacw(shift, zero);
            self->transform.position = EE_vadd_xyzw(
                self->transform.position, EE_qmtc2_ni(EE_ppacw(hi, lo)));
        }
    }
}
