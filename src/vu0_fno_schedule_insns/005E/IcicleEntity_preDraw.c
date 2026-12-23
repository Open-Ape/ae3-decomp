/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-schedule-insns for instruction order and register allocation. */
#include "common.h"
s32 func_00267F8C(void *, void *);
void func_00285774(s32, s128, f32, s32, s32);
void EntityStateMachine_preDraw(void **);
typedef struct Matrix Matrix;
typedef struct Object Object;
Matrix *func_0037A1CC(Object *);
void func_00441F40(void *);
s128 func_0044BD3C(f32, f32, f32, f32);

typedef float v4sf __attribute__((vector_size(16)));

v4sf *func_00441F70(v4sf *, v4sf *, v4sf *);

static inline s128 EE_vsub_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(11, x, y, x); }
static inline s128 EE_vsub_xzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(13, x, y, x); }
static inline s128 EE_vsub_yzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(14, x, y, x); }

void IcicleEntity_preDraw(void *arg0)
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
  u8 flag = *(u8 *)(arg0 + 0x1CC);
  void *model = *(void **)(arg0 + 0x110);
  *(u8 *)(arg0 + 0x1BC) = flag;
  EntityStateMachine_preDraw(model);
  *((s128 *) (((s8 *) arg0) + 0x30)) = (s128) (*((s128 *) (((s8 *) arg0) + 0x120)));
  temp_s1 = func_0037A1CC(arg0 + 0x120);

  temp_f20 = *((f32 *) (((s8 *) arg0) + 0x1A4));
  func_00441F40(sp + 0x80);
  temp_vf1 = (s128) func_0044BD3C(temp_f20, temp_f20, temp_f20, 0.0f);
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
  func_00441F40(sp);
  func_00441F70((v4sf *)sp, (v4sf *)temp_s1, (v4sf *)(sp + 0x40));
  func_00267F8C(*((void **) (((s8 *) arg0) + 0x1A0)), sp);
  *((_Bool *) (((s8 *) arg0) + 0x1B4)) = 0;
  func_00285774(4, *((s128 *) (((s8 *) arg0) + 0x30)), 20.0f, (s32)arg0, 0);
}
