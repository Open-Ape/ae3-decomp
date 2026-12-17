// func_005ADCBC (D2/D1), func_005ADE5C (D0).
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: use the VU constant vector */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Reset {
    f32 zero;
    v4si first, second, third;
    Matrix matrix;
    s32 value;
    char pad84[12];
    bool a, b;
    f32 time, speed;
};
struct Table {
    virtual void slot0();
    virtual void slot1();
    virtual f32 *get(v4si) throw();
};
struct Data {
    char pad[0x80];
    Table *table;
};
struct Actor { char pad[0x478]; bool flag; };
struct B_005ADCBC {
    virtual void key();
    virtual ~B_005ADCBC() throw();
    char pad4[0x1C];
    Actor *owner;
    char pad24[0x10];
    Reset *state;
    Data *data;
    bool flag;
    char pad3D[0x13];
    void *member;
};
extern "C" {
extern v4si D_00710FB0, D_00710E20;
extern char D_006B3750[], D_006B1BC0[];
void func_0037A6DC(f32 *, f32) throw();
s128 func_0044BD3C(f32, f32, f32, f32) throw();
void func_00441F40(Matrix *) throw();
int func_0037D348() throw();
void func_00344728(Actor *) throw();
void func_003214CC(void **) throw();
void func_00351358(void *) throw();
}
static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = (u128)(v4si)w;
    m.y = (u128)(v4si)y;
    m.x = (u128)x;
    m.z = (u128)z;
    return Matrix(m);
}

B_005ADCBC::~B_005ADCBC() throw()
{
    if (data) {
        f32 *v = data->table->get(D_00710FB0);
        f32 tmp;
        func_0037A6DC(&tmp, v[1]);
        v[0] = tmp;
    }
    Reset *p = state;
    if (p) {
        p->zero = 0.0f;
        p->value = 0;
        f32 f = p->zero;
        v4si pos = (v4si)func_0044BD3C(f, f, f, 1.0f);
        p->third = pos;
        p->second = pos;
        p->first = pos;
        p->matrix = Identity();
        p->b = false;
        p->a = false;
        p->time = f;
        p->speed = f;
        if (func_0037D348())
            p->time = *((Table *)func_0037D348())->get(D_00710E20);
    }
    owner->flag = true;
    if (!flag)
        func_00344728(owner);
    member = D_006B3750;
    func_003214CC(&member);
    *(void **)this = D_006B1BC0;
    func_00351358(this);
}
