#include "common.h"
extern "C" {
extern char D_006BA3A8[];
extern char D_006BA3C8[];
s32 EntityHandle_isValid(void *);
int sprintf(char *, const char *, ...);
}

struct Vec4 {
    u128 q;
};

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

inline ElemRef::operator f32() const
{
    s32 shift = i * 4;
    /* matching device: keep the vector in t6 and the byte offset in t7. */
    register u128 data asm("t6") = p->q;
    u128 t;
    /* matching device: wait for the shift amount, then extract the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,$0,%1" : "=r"(t) : "r"(data), "r"(shift));
    f32 f;
    /* matching device: move the low word to the float result. */
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

struct Param {
    u8 pad0[0x8];
    u8 f8[0x8];
    Vec4 *value;
    s32 axis;
};

extern "C" char *func_00452408(Param *p, char *buf)
{
  char *r;
  if (!EntityHandle_isValid(p->f8))
  {
    r = D_006BA3A8;
  }
  else
  {
    ElemRef c(p->value, p->axis);
    sprintf(buf, D_006BA3C8, (f32) c);
    r = buf;
  }
  return r;
}
