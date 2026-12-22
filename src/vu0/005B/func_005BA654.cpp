/* Constructor of a placed character: loads the model by name, applies its start clip, sets up the two
 * side poses and up to four extra part poses, and creates the controller and the drawing item.
 * Built with -mvu0-use-vf1-vf31 for the identity matrices from vf0. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((mode(V4SF)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register v4sf vf0 asm("vf0");

/* Asset names are compared and copied as two quadwords. */
struct Name {
    enum FirstHalf { kFirstHalf };
    s128 lo; mutable s128 hi;
    Name() { lo = 0; hi = 0; }
    Name(FirstHalf) { *(m2c_ee_v4si *)&lo = (m2c_ee_v4si)(s128)0; }
    Name(const Name &n) { *this = n; }
    bool Empty() const;
};

/* matching device: test the packed comparison in the low 64 bits. */
static inline bool Equal(s128 a, s128 b)
{
    u64 bits = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(bits));
    return result;
}
inline bool Name::Empty() const { bool same = false; if (Equal(lo, 0)) same = Equal(hi, 0); return same; }

struct Vector {
    s128 q;
    Vector() {}
    Vector(s128 v) : q((s128)v) {}
};
struct Matrix;
struct Sub { s128 q[7]; };
struct Model { u8 pad[0xFC]; s32 id; };
struct Data {
    Vector position, direction;
    Model *model;
    Data(Model *m, const Vector &p, const Vector &d = Vector()) : position(p), direction(d), model(m) {}
};
struct Handler { void (**methods)(Handler *, Data *); };
struct Params {
    u8 pad[0x20];
    Handler *handler;
    u8 pad24[12];
    Name base;
    u8 pad50[0x20];
    Name key, anim, left, right, extra[4];
    bool swap;
    u8 pad171[0x3F];
};
struct Self;
struct Child { const char *methods; u8 pad[0x3C]; f32 timer; u8 pad44[12]; };

/* matching device: the calls below are declared with the types used here; the definitions of func_0023C3D8, func_0028197C,
 * func_0027F8CC, func_0023F6C4, func_00241200 and func_00378AEC take plain words or fewer arguments. */
extern "C" {
extern const char D_007158B0[], D_007158C0[], D_007158C8[];
extern const char D_006B41D8[], D_006B4248[], D_006B4210[];
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
void func_00441F40(Matrix *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Name func_0035AB88(const char *);
Model *func_0027F8CC(void *, const Name *, const Matrix *, s32);
void func_0037A6DC(f32 *, f32);
void func_00379864(Sub *);
void func_0037D5C0(void *);
void func_0023C3D8(s32, const Name *);
Sub func_00379B9C(const Name &, s32);
void *func_0023F4A0();
void func_0023F6C4(void *, const Name *, Model *);
void *func_002410F8();
void func_00241200(void *, const Name *, Model *);
void func_00378AEC(void *, Self *);
void func_00378100(Child *, const Name &);
void func_00378820(void *, Child *);
void func_005BAD90(void *, Self *);
void func_00238AE8(void *);
}
void *operator new(unsigned int);
inline void *operator new(unsigned int, void *p) { return p; }
struct Part : Sub { Part() { func_00379864(this); } };
struct Parts { Part part[4]; };

struct Matrix {
    s128 q[4];
    Matrix() { func_00441F40(this); }
    Matrix(int) {}
};

static inline void SetIdentity(Matrix &out)
{
    Matrix work;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vf0));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    work.q[1] = y;
    work.q[2] = z;
    work.q[3] = w;
    work.q[0] = x;
    out = work;
}

struct Self {
    const char *methods;
    u8 pad4[0x54];
    const char *second;
    bool enabled;
    s32 unk60, unk64;
    s32 unk68;
    bool mirror;
    Self *owner;
    u8 pad74[12];
    Params params;
    Model *model;
    u8 pad234[12];
    Data data;
    f32 timer;
    Matrix a, b;
    Sub left, right;
    Sub *primary, *secondary;
    Sub current;
    s32 index, unk464;
    void *control, *item;
    f32 time;
    bool active;
    s32 state478[2];
    Sub parts[4];
    s32 count, state;

    /* Clears the part state and tells whether no clip is named.
     * matching device: the memory operands fix the order of the stores around the first half of the test. */
    bool NoAnimation(const Name &none)
    {
        bool same = false;
        s32 first;
        u64 mask = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(params.anim.lo, 0));
        count = 0;
        asm("nor %0,$0,%1" : "=r"(mask) : "r"(mask), "m"(none.lo));
        /* matching device: stored as a vector, which may alias every other type. */
        *(m2c_ee_v4si *)&none.hi = (m2c_ee_v4si)(s128)0;
        asm("sltiu %0,%1,1" : "=r"(first) : "r"(mask), "m"(active));
        state = 0;
        active = false;
        if (first) same = Equal(params.anim.hi, 0);
        return same;
    }
    __attribute__((always_inline)) Name PartName(s32 i)
    {
        if (i == 0) return params.extra[0];
        if (i == 1) return params.extra[1];
        if (i == 2) return params.extra[2];
        if (i == 3) return params.extra[3];
        return Name();
    }
};

extern "C" void func_005BA654(Self *self, const Params *params)
{
    func_0020AE70(self, D_007158B0, sizeof(Self), &params->base, 5);
    self->methods = D_006B41D8;
    bool swap = params->swap;
    self->enabled = swap;
    self->unk64 = 9;
    self->unk60 = 9;
    self->second = D_006B4248;
    self->unk68 = 0;
    self->mirror = swap;
    self->owner = self;
    self->params = *params;
    {
        Matrix m(0);
        SetIdentity(m);
        self->model = func_0027F8CC(func_0028197C(func_00281870(), func_0035AB88(D_007158C0)), &params->key, &m, 0);
    }
    self->data.position = Vector(m2c_ee_vec4_bits(0, 0, 0, 1));
    self->data.direction = Vector(m2c_ee_vec4_bits(0, 0, 1, 0));
    self->data.model = self->model;
    func_0037A6DC(&self->timer, 0);
    func_00441F40(&self->a);
    func_00441F40(&self->b);
    func_00379864(&self->left);
    func_00379864(&self->right);
    func_00379864(&self->current);
    self->index = 0;
    func_0037A6DC(&self->time, 0);
    func_0037D5C0(self->state478);
    Sub *part = self->parts;
    s32 n = 3;
    do func_00379864(part++); while (--n != -1);
    const Name *anim = &self->params.anim;
    if (!self->NoAnimation(Name(Name::kFirstHalf))) func_0023C3D8(self->model->id, anim);
    self->data = Data(self->model, Vector(m2c_ee_vec4_bits(0, 0, 0, 1)));
    self->left = func_00379B9C(Name(params->left), 0);
    self->right = func_00379B9C(Name(params->right), 0);
    Sub *primary = &self->left;
    if (params->swap) primary = &self->right;
    Sub *secondary = &self->left;
    if (params->swap != 1) secondary = &self->right;
    s32 same = false;
    u64 mask = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(self->params.extra[0].lo, 0));
    /* matching device: invert the packed comparison flags as one doubleword. */
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(mask));
    s32 first;
    /* matching device: the memory operands and the two empty statements order the test among the copied quadwords. */
    asm("sltiu %0,%1,1" : "=r"(first) : "r"(mask), "m"(self->primary));
    asm("" : "=m"(self->primary) : "m"(self->primary));
    asm("" : "+r"(first) : "m"(self->primary), "m"(self->right.q[0]));
    self->primary = primary;
    self->secondary = secondary;
    if (first) same = (u8)Equal(self->params.extra[0].hi, 0);
    /* matching device: the flag is a word that is tested as a byte. */
    if ((same & 0xFF) == 0) {
        for (s32 i = 0; i < 4; i++) {
            Name name = self->PartName(i);
            if (!name.Empty()) {
                s32 slot = i * sizeof(Sub);
                Sub part = func_00379B9C(name, 0);
                slot += (s32)self;
                ((Self *)slot)->parts[0].q[0] = part.q[0];
                ((Self *)slot)->parts[0].q[1] = part.q[1];
                ((Self *)slot)->parts[0].q[2] = part.q[2];
                ((Self *)slot)->parts[0].q[3] = part.q[3];
                ((Self *)slot)->parts[0].q[4] = part.q[4];
                ((Self *)slot)->parts[0].q[5] = part.q[5];
                ((Self *)slot)->parts[0].q[6] = part.q[6];
                self->count++;
            }
        }
        self->primary = &self->parts[0];
        self->secondary = &self->parts[1];
    }
    if (self->params.handler) self->params.handler->methods[0](self->params.handler, &self->data);
    func_0023F6C4(func_0023F4A0(), &params->key, self->model);
    func_00241200(func_002410F8(), &params->key, self->model);
    {
        Matrix m(0);
        SetIdentity(m);
        self->a = m;
        self->b = m;
    }
    void *control = operator new(4);
    func_00378AEC(control, self);
    self->control = control;
    Child *child = (Child *)operator new(sizeof(Child));
    func_00378100(child, func_0035AB88(D_007158C8));
    child->methods = D_006B4210;
    func_0037A6DC(&child->timer, 0);
    func_00378820(self->control, child);
    self->current = *self->primary;
    void *item = operator new(0x80);
    func_005BAD90(item, self);
    self->item = item;
    func_00238AE8(item);
}
