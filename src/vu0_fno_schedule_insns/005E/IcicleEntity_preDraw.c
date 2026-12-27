/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-schedule-insns for instruction order and register allocation. */
#include "common.h"
#include "game/entity/IcicleEntity.h"
s32 Model_setMatrix(void *, void *);
void collision_addSphere(s32, s128, f32, s32, s32);
void EntityStateMachine_preDraw(void **);
typedef struct Matrix Matrix;
typedef struct Object Object;
Matrix *EntityTransform_makeMatrix(Object *);
void Matrix_construct(void *);
s128 simd_Vector_make(f32, f32, f32, f32);

typedef float v4sf __attribute__((vector_size(16)));

v4sf *Matrix_multiply(v4sf *, v4sf *, v4sf *);

static inline s128 EE_vsub_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(11, x, y, x); }
static inline s128 EE_vsub_xzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(13, x, y, x); }
static inline s128 EE_vsub_yzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(14, x, y, x); }

void IcicleEntity_preDraw(IcicleEntity *self)
{
  u8 sp[0xc0] __attribute__((aligned(16)));
  f32 temp_f20;
  s128 temp_vf1;
  s128 temp_vf1_2;
  s128 temp_vf2;
  s128 temp_vf3;
  void *temp_s1;
  /* matching device: use the constant W column in vf0. */
  register v4sf unit asm("vf0");
  u8 flag = *(u8 *)((u8 *)self + 0x1CC);
  void *model = self->states;
  *(u8 *)((u8 *)self + 0x1BC) = flag;
  EntityStateMachine_preDraw(model);
  *((s128 *) (((s8 *) self) + 0x30)) = (s128) (*((s128 *) (((s8 *) self) + 0x120)));
  temp_s1 = EntityTransform_makeMatrix(&self->transform.position);

  temp_f20 = *((f32 *) (((s8 *) self) + 0x1A4));
  Matrix_construct(sp + 0x80);
  temp_vf1 = (s128) simd_Vector_make(temp_f20, temp_f20, temp_f20, 0.0f);
  temp_vf3 = EE_vsub_xyw(temp_vf1, temp_vf1);
  temp_vf2 = EE_vsub_yzw(temp_vf1, temp_vf1);
  *((s128 *) (((s8 *) sp) + 0x70)) = (s128) unit;
  *((s128 *) (((s8 *) sp) + 0xB0)) = (s128) unit;
  *((s128 *) (((s8 *) sp) + 0x60)) = temp_vf3;
  temp_vf1_2 = EE_vsub_xzw(temp_vf1, temp_vf1);
  *((s128 *) (((s8 *) sp) + 0x40)) = temp_vf2;
  *((s128 *) (((s8 *) sp) + 0x80)) = temp_vf2;
  *((s128 *) (((s8 *) sp) + 0xA0)) = temp_vf3;
  *((s128 *) (((s8 *) sp) + 0x50)) = temp_vf1_2;
  *((s128 *) (((s8 *) sp) + 0x90)) = temp_vf1_2;
  Matrix_construct(sp);
  Matrix_multiply((v4sf *)sp, (v4sf *)temp_s1, (v4sf *)(sp + 0x40));
  Model_setMatrix(*((void **) (((s8 *) self) + 0x1A0)), sp);
  *((_Bool *) (((s8 *) self) + 0x1B4)) = 0;
  collision_addSphere(4, *((s128 *) (((s8 *) self) + 0x30)), 20.0f, (s32)self, 0);
}
