/* matching device: -Os -G0 -mvu0-use-vf1-vf31 (flag folder) selects the VU0 register set of this file. */
#include "m2c_ee_packed.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* Member names are guesses. The types are what the schedule needs: the output position is a float vector (its
   store orders against every later load), the model's vectors are 128-bit integers. */
typedef struct { v4sf pos; f32 scale; } Out;
typedef struct { u8 pad0[0x80]; Out *a; v4sf *b; } Gfx;
typedef struct {
    u8 pad0[0x20];
    u128 q20;
    u8 pad30[0x2C];
    f32 f5C;
    u8 pad60[0x80];
    u128 qE0;
    u8 padF0[0x170];
    s128 q260;
    u8 pad270[0x390];
    u128 q600;
} Model;
typedef struct {
    u8 pad0[0x20];
    Model *model;
    u8 pad24[8];
    Gfx *gfx;
} Obj;

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    /* matching device: insert the Y lane into the low pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

void func_0058FD2C(Obj *p)
{
  Model *m = p->model;
  Gfx *g = p->gfx;
  Out *o = g->a;
  v4sf *dst;
  v4sf dir;
  v4si point;
  f32 height;
  v4sf v;

  *(u128 *)&o->pos = m->q600;
  dst = g->b;
  dir = (v4sf)m->qE0;
  o->scale = 7.0f;
  point = (v4si)m->q20;
  height = m->f5C;
  v = __builtin_mips5900_vmulf(15, dir, 6.0f, dir);
  v = __builtin_mips5900_vadd(15, (v4sf) SetY(point, height), v, v);
  v = __builtin_mips5900_vadd(15, v, (v4sf) m2c_ee_vec4_bits(0.0f, 8.0f, 0.0f, 0.0f), v);
  *dst = v;
  m->q260 = m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f);
}
