/* Constructor body of an animated actor: copies its parameters, creates its model, fader and event list, starts the
   first clip and places the actor from the first pose. Names and layouts are inferred. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* A 32-byte name string. */
struct Name {
    char text[32];
    /* matching device: clear the name through vector stores so the following test stays behind them. */
    Name() { ((Words *)this)[0] = (Words)(s128)0; ((Words *)this)[1] = (Words)(s128)0; }
} __attribute__((aligned(16)));

static inline bool Eq128(s128 a, s128 b)
{
    u64 lanes = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 test;
    /* matching device: invert the comparison as its own step, so that it is not folded into the zero test. */
    asm("nor %0,$0,%1" : "=r"(test) : "r"(lanes));
    test = test < 1;
    s32 equal;
    /* matching device: emits nothing; reads the flag as a 32-bit value without a sign extension. */
    asm("" : "=r"(equal) : "0"(test));
    return equal;
}

struct Matrix;
extern "C" Matrix *func_00441F40(Matrix *);
struct Matrix {
    s128 row[4];
    Matrix() {}
};

/* Layouts are inferred from the parameter copy, the allocation sizes and the callees. */
static inline bool IsEmpty(const s128 &first, const s128 &second, const Name &)
{
    return Eq128(first, 0) && Eq128(second, 0);
}
struct Params {
    Name n00, id, model, listener, start, scale;
    f32 fade;
};
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Event { const void *vt; u8 pad4[0x3C]; f32 timer; u8 pad44[0xC]; };
struct Pose { s128 position; f32 x, y, z, w, scale[4]; };
struct Clip {
    virtual void f00();
    virtual void Release();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual f32 Length();
    virtual void Sample(Pose *, f32, s32);
};
struct Handle {
    Clip *clip;
    ~Handle() { if (clip) clip->Release(); }
};
struct Target {
    s128 position, direction;
    union { Model *model; s128 raw; };
};
struct Actor {
    const void *vt;
    u8 pad4[0xC], tag[0x20];
    s128 position;
    u8 pad40[0x1C];
    const void *vt5C;
    bool b60;
    s32 w64, w68, w6C;
    bool b70;
    Params params;
    Model *model;
    Target target;
    s32 clip;
    f32 f194, f198;
    Matrix world, base;
    f32 f220;
    u8 pad224[0xC], fader[0x30], state[4];
    s32 **list;
    u8 pad268[8], placement[0x70];
    s128 origin, rotation;
    f32 f300, f304, f308;
    bool b30C;
    s32 current;
    s128 startRotation;
    void *w330;
    f32 f334, f338;
    Matrix change;
    bool b380, b381;
};

extern "C" {
extern const char D_00717E00[], D_00717E10[], D_00717E18[], D_00717E20[];
extern const char D_006B4CB0[], D_006B4D58[], D_006B4D20[], D_006B4CE8[];
/* matching device: names, matrices and vectors are declared with the layouts of this file. Some definitions use other
   type names, a plain address or a word for the same argument. */
void func_0020AE70(Actor *, const char *, u32, const Name *, s32);
void func_0037A6DC(f32 *, f32);
void *func_00281870();
Name func_0035AB88(const char *) throw();
s32 func_0028197C(void *, const Name &);
Model *func_0027F8CC(s32, const Name *, const Matrix *, s32);
/* matching device: the definition takes the names by value; here they go by reference, since by value they would be
   copied a second time. */
void func_003809E8(void *, const Name &, const Name &, const Name &, f32);
void func_0037A778(void *, s32);
void func_00379864(void *);
void func_0023C3D8(Skeleton *, const Name *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void *func_0023F4A0();
s32 func_0023F6C4(void *, const Name *, Model *);
void *func_002410F8();
/* matching device: the definition uses only the first argument. */
void func_00241200(void *, const Name *, Model *);
void *_Znwj(unsigned);
void _ZdlPv(void *);
void func_00378AEC(s32 **, Actor *);
s32 func_00385310(void *);
void func_0025F5DC(Handle *, s32);
s128 func_005D59A4(Actor *, f32);
/* matching device: the definition is a constructor that takes the name by value. */
void func_00378100(Event *, const Name &);
void func_00378820(s32 **, Event *);
void func_005D4F14(Handle *);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_0047DAE4(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_005D47D0(Actor *self, const Params *p);
}

/* The rows of an identity matrix. */
static inline void IdentityRows(s128 zero, s128 &x, s128 &y, s128 &z, s128 &w)
{
    w = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    y = m2c_ee_pcpyud(w, zero);
    x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);
}

#define SET_ROWS(m) do { (m)[1] = y; (m)[3] = w; (m)[0] = x; (m)[2] = z; } while (0)
#define COPY_ROWS(m) do { (m)[0] = x; (m)[1] = y; (m)[2] = z; (m)[3] = w; } while (0)

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack each pair of float lanes separately. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 ClipLength(Actor *self)
{
    Handle *handle = (Handle *)::operator new(sizeof(Handle));
    func_0025F5DC(handle, self->clip);
    f32 length = handle->clip->Length();
    delete handle;
    return length;
}

void func_005D47D0(Actor *self, const Params *p)
{
    /* The original stores this vector without setting it first. */
    Vec direction;
    func_0020AE70(self, D_00717E00, sizeof(Actor), &p->id, 5);
    self->vt = D_006B4CB0;
    self->b60 = false;
    self->w68 = 9;
    self->w64 = 9;
    self->w6C = 0;
    self->b70 = false;
    self->vt5C = D_006B4D58;
    self->params = *p;
    Matrix a, b;
    Matrix *scratch = &b;
    Pair zero = (Pair)(s128)0;
    {
        func_00441F40(scratch);
        /* matching device: both matrices are filled row by row, in the order of the original stores. */
        const Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
        const Pair y = __builtin_mips5900_pcpyud(w, zero);
        (Pair &)b.row[3] = w;
        const Words x = __builtin_mips5900_prot3w((Words)y);
        (Pair &)b.row[1] = y;
        (Words &)a.row[0] = x;
        (Words &)b.row[0] = x;
        const Words z = __builtin_mips5900_prot3w(x);
        (Pair &)a.row[3] = w;
        (Words &)b.row[2] = z;
        (Pair &)a.row[1] = y;
        (Words &)a.row[2] = z;
    }
    void *registry = func_00281870();
    self->target.model = self->model =
        func_0027F8CC(func_0028197C(registry, func_0035AB88(D_00717E10)), &p->model, &a, 0);
    s128 origin = Pack(0.0f, 0.0f, 0.0f, 1.0f);
    self->target.direction = Pack(0.0f, 0.0f, 1.0f, 0.0f);
    self->target.position = origin;
    func_0037A6DC(&self->f194, 0.0f);
    func_0037A6DC(&self->f198, 1000.0f);
    func_00441F40(&self->world);
    /* matching device: 64 unused stack bytes, then the scale name. Its address is taken before the calls below, which
       moves one address computation in the first matrix block. */
    u8 spare[96] __attribute__((aligned(16)));
    Name *scale = (Name *)(spare + 64);
    func_00441F40(&self->base);
    func_0037A6DC(&self->f220, 0.0f);
    {
        Name empty;
        *scale = p->scale;
        Name start = p->start;
        func_003809E8(self->fader, *scale, start, empty, p->fade);
    }
    func_0037A778(self->state, 0);
    func_00379864(self->placement);
    func_0037A6DC(&self->f300, 0.0f);
    func_0037A6DC(&self->f304, 0.0f);
    func_0037A6DC(&self->f308, 0.0f);
    self->b30C = false;
    self->current = 0;
    func_0037A6DC(&self->f338, 0.0f);
    {
        func_00441F40(scratch);
        const Name *listener = &self->params.listener;
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        b.row[1] = y;
        self->b380 = false;
        self->b381 = false;
        self->w330 = 0;
        b.row[3] = w;
        b.row[0] = x;
        b.row[2] = z;
        self->change = b;
        self->f334 = 0.0f;
        self->origin = origin;
        if (!IsEmpty(((const s128 *)&self->params.listener)[0], ((const s128 *)&self->params.listener)[1], Name()))
            func_0023C3D8(self->model->skeleton, listener);
    }
    {
        Target target;
        target.position = origin;
        target.direction = (s128)direction;
        target.model = self->model;
        self->target = target;
    }
    self->clip = func_0025F14C(func_0025F0CC(), &p->start);
    func_0023F6C4(func_0023F4A0(), &p->model, self->model);
    func_00241200(func_002410F8(), &p->model, self->model);
    {
        func_00441F40(&a);
        s128 x, y, z, w;
        IdentityRows(0, x, y, z, w);
        SET_ROWS(a.row);
        COPY_ROWS(b.row);
        COPY_ROWS(self->world.row);
        COPY_ROWS(self->base.row);
    }
    s32 **list = (s32 **)_Znwj(4);
    func_00378AEC(list, self);
    self->list = list;
    Event *event;
    if (func_00385310(self->tag)) {
        self->b381 = true;
        f32 length;
        f32 *out = &length;
        func_0037A6DC(out, 0.0f);
        *out = ClipLength(self);
        func_005D59A4(self, length);
        event = (Event *)_Znwj(sizeof(Event));
        func_00378100(event, func_0035AB88(D_00717E18));
        event->vt = D_006B4D20;
        func_0037A6DC(&event->timer, 0.0f);
    } else {
        event = (Event *)_Znwj(sizeof(Event));
        func_00378100(event, func_0035AB88(D_00717E20));
        event->vt = D_006B4CE8;
        func_0037A6DC(&event->timer, 0.0f);
    }
    func_00378820(self->list, event);
    s128 still = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    self->rotation = still;
    f32 start;
    func_0037A6DC(&start, 0.0f);
    f32 time = start;
    Handle *handle = (Handle *)_Znwj(sizeof(Handle));
    func_0025F5DC(handle, self->clip);
    Pose pose;
    handle->clip->Sample(&pose, time, 0x111);
    func_005D4F14(handle);
    _ZdlPv(handle);
    /* matching device: the unused copy of the position is really stored. */
    volatile s128 saved;
    s128 position = pose.position;
    saved = position;
    s128 rotation = func_0044BD3C(pose.x, pose.y, pose.z, pose.w);
    Matrix c, d;
    func_00441F40(&c);
    a = *func_0047DAE4(&c, position);
    func_00441F40(&d);
    c = *func_00359E74(&d, rotation);
    func_00441F40(scratch);
    func_00441F70(scratch, &a, &c);
    self->position = self->origin = position;
    self->world = b;
    self->current = self->clip;
    self->startRotation = still;
}
