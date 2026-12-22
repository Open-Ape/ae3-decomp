/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "m2c_ee_packed.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    /* matching device: clear the name through vector stores so the following test stays behind them. */
    Name() { *(v4si *)&q[0] = (v4si)(s128)0; *(v4si *)&q[1] = (v4si)(s128)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

static inline bool Eq128(s128 a, s128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    /* matching device: reduce the packed equality mask to a flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
};
/* Layouts and names are inferred from the copies and the calls. */
struct Params {
    Name n00, n20, n40, n60, n80;
    v4si padA0[11];
    /* matching device: the empty name is only built; both halves are compared with zero through vector loads. */
    bool isEmpty(const Name &) { return Eq128((s128)*(v4si *)&n80.q[0], 0) && Eq128((s128)*(v4si *)&n80.q[1], 0); }
};
/* The copied blocks hold floats, so their copy may move across the quadword name loads. */
struct Sub { f32 data[28]; } __attribute__((aligned(16)));
struct FMatrix { f32 r[4][4]; } __attribute__((aligned(16)));
struct Extra { FMatrix m; Sub sub; };
struct Model { u8 pad[0xFC]; s32 fFC; };
struct Item;
struct Self {
    void *vt;
    u8 pad4[0x54];
    void *vt58;
    bool b5C;
    s32 w60, w64, w68;
    bool b6C;
    Params params;
    Extra extra;
    Sub sub270, sub2E0, sub350;
    Model *model;
    bool b3C4, b3C5, b3C6;
    Matrix matrix;
    s32 **owner;
    s32 w414;
    bool b418;
    Item *item;
    u8 tail[0x10];
};

extern "C" {
extern char D_00717FD0[], D_00717FE0[];
extern Name D_00717FB0;
extern void *D_006B4DE0[], *D_006B4E50[], *D_006B4E18[];
void func_0020AE70(void *, const char *, u32, void *, s32);
void func_00379B9C(Sub *, Name, s32) throw();
void func_00379864(Sub *);
void func_00381CCC(Item **, int);
void func_0037D5C0(void *);
const Matrix *func_0037A1CC(Sub *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void ***func_00281870();
s32 func_0028197C(void ***, const Name &);
Model *func_0027F8CC(s32, Name *, const Matrix *, s32);
void func_0023C3D8(s32, Name *);
void **func_0023F4A0();
s32 func_0023F6C4(void **, Name *, Model *);
void **func_002410F8();
void func_00241200(s32 *, Name *, Model *);
Name func_0035AB88(const char *);
void func_00378AEC(s32 **, s32);
void func_00378100(void **, const Name &);
void func_00378820(s32 **, void **);
void func_005D6660(Self *, Params *, Extra *);
}

static inline Matrix Identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.r[1] = y;
    m.r[3] = w;
    m.r[0] = x;
    m.r[2] = z;
    return m;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

void func_005D6660(Self *self, Params *p, Extra *extra)
{
    func_0020AE70(self, D_00717FD0, 0x430, &p->n20, 5);
    self->vt = D_006B4DE0;
    self->b5C = false;
    self->w64 = 9;
    self->w60 = 9;
    self->w68 = 0;
    self->b6C = false;
    self->vt58 = D_006B4E50;
    self->params = *p;
    self->extra = *extra;
    {
        /* matching device: reserve the two quadwords below the name argument. */
        v4si scratch[2];
        func_00379B9C(&self->sub270, p->n40, 1);
    }
    func_00379864(&self->sub2E0);
    func_00379864(&self->sub350);
    self->b3C4 = false;
    self->b3C5 = false;
    self->b3C6 = false;
    self->matrix = Identity();
    self->b418 = false;
    func_00381CCC(&self->item, (int)self);
    func_0037D5C0(self->tail);
    Matrix m = *(const Matrix *)&self->extra.m * *func_0037A1CC(&self->extra.sub);
    Name *pos = &p->n60;
    void ***mgr = func_00281870();
    s32 h = func_0028197C(mgr, Name(D_00717FB0));
    self->model = func_0027F8CC(h, pos, &m, 0);
    Name *target = &p->n80;
    if (!p->isEmpty(Name())) {
        func_0023C3D8(self->model->fFC, target);
    }
    func_0023F6C4(func_0023F4A0(), pos, self->model);
    func_00241200((s32 *)func_002410F8(), pos, self->model);
    s32 **owner = new s32 *;
    func_00378AEC(owner, (s32)self);
    self->owner = owner;
    void **a = (void **)::operator new(0x40);
    func_00378100(a, func_0035AB88(D_00717FE0));
    *a = D_006B4E18;
    func_00378820(self->owner, a);
}
