/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "game/entity/DropableEntity.h"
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
/* The copied blocks hold floats, so their copy may move across the quadword name loads. */
struct Sub { f32 data[28]; } __attribute__((aligned(16)));
struct FMatrix { f32 r[4][4]; } __attribute__((aligned(16)));
struct Extra { FMatrix m; Sub sub; };
struct Model { u8 pad[0xFC]; s32 fFC; };
struct Item;

extern "C" {
extern char D_00717FD0[], D_00717FE0[];
extern Name D_00717FB0;
extern void *DropableEntity_vtable[], *D_006B4E50[], *VWaitingIdle_006B4E18_vtable[];
void Entity_construct_base(void *, const char *, u32, void *, s32);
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
Name Octaword_fromText(const char *);
void func_00378AEC(s32 **, s32);
void EntityState_construct_base(void **, const Name &);
void EntityStateMachine_change(s32 **, void **);
void DropableEntity_construct(DropableEntity *, DropableEntitySettings *, Extra *);
}

/* matching device: the empty name is only built; both halves are compared with zero through vector loads. */
static inline bool hasNoAnimation(const DropableEntitySettings *p, const Name &)
{
    return Eq128((s128)(const v4si &)p->animation.lo, 0) && Eq128((s128)(const v4si &)p->animation.hi, 0);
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

void DropableEntity_construct(DropableEntity *self, DropableEntitySettings *p, Extra *extra)
{
    Entity_construct_base(self, D_00717FD0, 0x430, &p->name, 5);
    *(void **)self = DropableEntity_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.time = 0;
    self->trigger.next = false;
    self->trigger.vtable = D_006B4E50;
    self->settings = *p;
    *(Extra *)self->base = *extra;
    {
        /* matching device: reserve the two quadwords below the name argument. */
        v4si scratch[2];
        func_00379B9C((Sub *)&self->transform, *(Name *)&p->place, 1);
    }
    func_00379864((Sub *)&self->f2E0);
    func_00379864((Sub *)&self->local);
    self->touched = false;
    self->hit = false;
    self->plays = false;
    *(Matrix *)self->drag = Identity();
    self->f418 = false;
    func_00381CCC((Item **)&self->visibility, (int)self);
    func_0037D5C0(self->messages);
    Matrix m = *(const Matrix *)self->base * *func_0037A1CC((Sub *)&self->carried);
    Name *model = (Name *)&p->model;
    void ***mgr = func_00281870();
    s32 h = func_0028197C(mgr, Name(D_00717FB0));
    self->model = func_0027F8CC(h, model, &m, 0);
    Name *animation = (Name *)&p->animation;
    if (!hasNoAnimation(p, Name())) {
        func_0023C3D8(((Model *)self->model)->fFC, animation);
    }
    func_0023F6C4(func_0023F4A0(), model, (Model *)self->model);
    func_00241200((s32 *)func_002410F8(), model, (Model *)self->model);
    s32 **owner = new s32 *;
    func_00378AEC(owner, (s32)self);
    self->states = (EntityStateMachine *)owner;
    void **a = (void **)::operator new(0x40);
    EntityState_construct_base(a, Octaword_fromText(D_00717FE0));
    *a = VWaitingIdle_006B4E18_vtable;
    EntityStateMachine_change((s32 **)self->states, a);
}
