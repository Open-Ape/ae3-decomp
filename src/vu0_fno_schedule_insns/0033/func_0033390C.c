/* matching device: -fno-schedule-insns preserves the row load order. */
#include "common.h"
s32 func_0023CE90(void *);

typedef float v4sf __attribute__((vector_size(16)));

static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }

void func_0033390C(void *arg0)
{
  /* matching device: vf0 supplies the homogeneous W lane. */
  register v4sf vz asm("vf0");
  u8 sp[0x40] __attribute__((aligned(16)));
  s128 *output;
  s128 translation;
  s128 row0;
  s128 result;
  s128 point;
  s32 offset;
  s32 matrices;
  s32 i;
  void *model;
  u8 * slot;

  model = *((void **) (((s8 *) (*(*((void ***) (((s8 *) arg0) + 4))))) + 0xFC));
  matrices = func_0023CE90(model);
  i = 0;
  output = arg0 + 0xF0;
  *(s128 *)(sp + 0x0) = *(s128 *)(model + 0x80);

  *(s128 *)(sp + 0x10) = *(s128 *)(model + 0x90);
  *(s128 *)(sp + 0x20) = *(s128 *)(model + 0xA0);
  *(s128 *)(sp + 0x30) = *(s128 *)(model + 0xB0);
  do
  {
    offset = i * 4;
    slot = (u8 *)(offset + (s32)arg0);
    /* matching device: keep indexed and base-first addresses distinct. */
    asm("" : "+r"(slot));
    translation = *(s128 *)(sp + 0x30);
    i += 1;
    point = *((s128 *) (((s8 *) (matrices + ((*((s32 *) (((s8 *) slot) + 0xD0))) << 6))) + 0x30));
    row0 = *(s128 *)(sp + 0x0);
    result = (**(s128 **)(arg0 + offset + 0xC0) = EE_vmaddw_xyzw(
        EE_vmaddaz_xyzw(
            EE_vmadday_xyzw(EE_vmulax_xyzw(row0, point), *(s128 *)(sp + 0x10), point),
            *(s128 *)(sp + 0x20), point),
        translation, (s128)vz));
    *output = result;
    output += 1;
  }
  while (i < 2);
}
