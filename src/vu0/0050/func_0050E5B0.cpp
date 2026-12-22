/* matching device: the folder flags let the vector builtins use vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}

struct Vec4 { u128 q; };
struct Matrix;
extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

extern "C" {
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: a quadword integer here; the definition takes a float vector. */
Matrix *func_00359E74(Matrix *, u128);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
/* matching device: quadword integers here; the definition uses float vectors. */
u128 func_0044C3DC(u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), func_0036DBF4(half));
}

static inline u128 Euler(u128 a)
{
    u128 qx = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(F(a)) * 0.5f);
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(F(a)) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(F(a)) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *func_00359E74(&tmp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* matching device: the copy constructor assigns the whole record, which keeps the address of the new name in use. */
struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &n) { *this = n; }
};

/* Inferred from the 192-byte copy and the joint and handle lookups. */
struct Data {
    Name key;
    u8 pad[0x80];
    u8 joint;
    s32 index, mode;
    u8 rotate;
    u128 angles;
};
struct Item { u8 pad[0x14]; f32 time; };
struct Handle { u16 id, generation; };
struct Record { Handle handle; Item *item; Data data; };
struct Pose { Matrix m; u128 scale; };
struct Model { u8 pad[0x50]; Matrix matrix; u8 gap[0x6C]; void *bones; };
struct Filter { virtual void unused(); virtual int apply(Item *, Data *); };
struct Obj { u8 pad[4]; Model *model; u8 gap[4]; Filter *filter; void *cache; };

extern "C" {
void func_0050E270(Data *);
void func_0025EAD8(void *);
/* matching device: the definition takes the item address as a plain word. */
Record *func_0025EB60(void *, Item *);
Record *func_0025EBA4(void *);
/* matching device: a word result here; the definition returns bool. */
s32 func_0025E394(Data *, Item *, s32);
/* matching device: a word result here; the definition returns bool. */
s32 func_0025E5EC(Data *, Model *);
/* matching device: the definition returns the address as a plain word. */
Matrix *func_0023CE90(void *);
void *func_00268AA4(Model *);
/* matching device: the definition reads only the first argument; the call passes three. */
s32 func_00256490(void *, s32, Matrix *);
Pose *func_001652A8(Handle *);
s32 func_001651E4(Handle *);
void func_0015DF6C(Pose *, Matrix *);
Handle *func_0016563C(Handle *, Name *, const Matrix *);
/* matching device: the definition takes the handle address as a plain word. */
void func_0025E7C8(Handle *, s32);
}

static inline Matrix translation(const Matrix &m)
{
    Matrix r;
    v2di zero = (v2di)(u128)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    r.r[3].q = (u128)w;
    r.r[0].q = Q(x);
    r.r[1].q = (u128)y;
    r.r[2].q = Q(z);
    Matrix t = r;
    t.r[3] = m.r[3];
    return t;
}

extern "C" void func_0050E5B0(Obj *self, Item *item, s32 arg)
{
    Data data;
    Record *entry = 0;
    func_0050E270(&data);
    Data *p = &data;

    if (self->cache) {
        func_0025EAD8(self->cache);
        if (item->time >= 0)
            entry = func_0025EB60(self->cache, item);
        if (!entry) {
            entry = func_0025EBA4(self->cache);
            if (!entry)
                return;
            entry->item = item;
            if (!func_0025E394(&entry->data, item, arg) || !func_0025E5EC(&entry->data, self->model))
                return;
        }
        data = entry->data;
    } else if (!func_0025E394(&data, item, arg) || !func_0025E5EC(&data, self->model)) {
        return;
    }
    if (!self->filter->apply(item, p))
        return;
    Matrix m;
    if (p->joint) {
        Model *model = self->model;
        m = model->matrix * func_0023CE90(model->bones)[p->index];
    } else if (!func_00256490(func_00268AA4(self->model), p->index, &m)) {
        return;
    }
    m = m * Rotation(Euler(p->angles));
    Name key = p->key;
    Handle handle;
    if (self->cache) {
        Pose *pose = func_001652A8(&entry->handle);
        if (func_001651E4(&entry->handle))
            func_0015DF6C(pose, &m);
        else {
            func_0016563C(&handle, &key, &m);
            entry->handle = handle;
            *pose = *func_001652A8(&entry->handle);
        }
        if (!p->rotate) {
            u128 scale = pose->scale;
            Matrix t = translation(m);
            pose->m.r[0] = t.r[0];
            pose->m.r[1] = t.r[1];
            pose->m.r[2] = t.r[2];
            pose->m.r[3].q = func_0044C3C8(t.r[3].q, 1.0f);
            pose->scale = scale;
        }
        func_0025E7C8(&entry->handle, p->mode);
    } else if (p->rotate)
        func_0016563C(&handle, &key, &m);
    else {
        Matrix t = translation(m);
        func_0016563C(&handle, &key, &t);
    }
}
