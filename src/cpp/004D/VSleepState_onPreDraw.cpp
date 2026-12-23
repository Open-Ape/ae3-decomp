#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* matching device: a scoped destructor keeps the final draw call in this frame. */
struct Scope {
    ~Scope() {}
};

/* matching device: pack the two float pairs before combining the four lanes. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    v4si v;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

struct Entry {
    u8 pad[0x10];
    char name[0x3C0 - 0x10];
    v4si pos;
    v4si rot;
    v4si scale;
    Matrix m;
    u8 pad2[0x10];
    u8 active;
};

struct VSleepState {
    u8 pad[0x14];
    Entry *e;
};

extern "C" {
Matrix *func_0037A1CC(void *) throw();
Matrix *func_00359E74(Matrix *, v4si) throw();
void func_0028572C(s32, v4si, Matrix, v4si, Entry *, s32) throw();
s32 isDebugDisplayOn(void) throw();
void func_00247C1C(DbgDraw *, const Matrix *, v4si, s32) throw();
void func_00247918(DbgDraw *, v4si, const char *, s32) throw();
}

static inline Matrix RotMatrix(v4si rot)
{
    Matrix m;
    return *func_00359E74(&m, rot);
}

extern "C" void VSleepState_onPreDraw(VSleepState *o)
{
  Scope scope;
  if (!o->e->active)
  {
    return;
  }
  func_0037A1CC(&o->e->pos);
  Entry *e = o->e;
  v4si scale = e->scale;
  v4si rot = e->rot;
  const Matrix m = RotMatrix(rot);
  v4si pos0 = o->e->pos;
  func_0028572C(1, pos0, m, scale, e, 0);
  if (isDebugDisplayOn())
  {
    v4si color = MakeVec4(1.0f, 0.0f, 1.0f, 1.0f);
    const Matrix *em = &o->e->m;
    func_00247C1C(&GetD_0072C6E0(), em, color, 0);
    v4si pos = o->e->pos;
    const char *name = o->e->name;
    func_00247918(&GetD_0072C6E0(), pos, name, 0);
  }
}
