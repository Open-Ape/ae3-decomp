#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void *entities_find();
extern s128 D_007082E0; /* "Trigger" */

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* matching device: tie the low-word result to the vector operand */
static inline s32 EE_wordx(s128 a) { register s32 r asm("t5"); __asm__("sll %0,%1,0" : "=r"(r) : "0"(a)); return r; }
/* Gives the nearest following path sequence whose trigger is off, probably a shelter without danger; 0 if there is
 * none or an object is missing. */
void *pathSequence_findShelterNext(void *arg0, s128 arg1) {
    f32 var_f20;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s128 temp_vf2;
    s32 temp_s0;
    s32 temp_t6;
    s32 temp_t7_2;
    s32 var_s2;
    void **temp_t7;
    Entity *entity;
    void *temp_s3;
    TriggerPart *trigger;
    void *var_s5;
    void *var_t7;

    var_t7 = NULL;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x54);
    if (temp_s0 != 0) {
        var_s2 = 0;
        var_f20 = 3.4028235e38f;
        var_s5 = NULL;
        if (temp_s0 > 0) {
loop_2:
            temp_t6 = var_s2 << 5;
            temp_t7 = (void **)((var_s2 * 4) + M2C_FIELD(arg0, s32 *, 0x50));
            var_s2 += 1;
            temp_s3 = *temp_t7;
            entity = entities_find(M2C_FIELD(arg0, s32 *, 0x48) + temp_t6);
            if (entity != NULL) {
                trigger = entity->vtable->query(entity, D_007082E0);
                var_t7 = NULL;
                if (trigger != NULL) {
                    temp_vf2 = EE_qmtc2_ni(arg1);
                    if (trigger->on == 0) {
                        temp_vf1 = EE_vsub_xyzw((s128) M2C_FIELD(temp_s3, s128 *, 0x20), temp_vf2);
                        temp_vf1_2 = EE_vmul_xyzw(temp_vf1, temp_vf1);
                        temp_vf1_3 = EE_vaddy_xyw(temp_vf1_2, temp_vf1_2);
                        temp_t7_2 = EE_wordx(EE_qmfc2_ni(EE_vaddz_xyzw(temp_vf1_3, temp_vf1_3)));
                        if (WordFloat(temp_t7_2) < var_f20) {
                            var_f20 = WordFloat(temp_t7_2);
                            var_s5 = temp_s3;
                        }
                    }
                    if (var_s2 >= temp_s0) {
                        goto block_8;
                    }
                    goto loop_2;
                }
            } else {
                var_t7 = NULL;
            }
        } else {
block_8:
            var_t7 = var_s5;
        }
    }
    return var_t7;
}
