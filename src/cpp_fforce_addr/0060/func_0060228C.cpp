/* matching device: -Os -G0 -fforce-addr preserves register allocation and scheduling. */
#include "common.h"
#include "mmi.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    int nonempty(volatile Name &zero) const
    {
        zero.a = 0;
        Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)(u128)0);
        zero.b = 0;
        int flag;
        /* matching device: finish the test after the second empty-name store. */
        asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(cmp), "m"(zero.b));
        bool empty = flag && EQ128_ZERO(b);
        return !empty;
    }
    bool empty() const { return EQ128_ZERO(a) && EQ128_ZERO(b); }
    bool copyAndCompare(Name &n, const Name &v) const
    {
        u128 lo = v.a, hi = v.b;
        Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)lo);
        /* matching device: compare the low half before copying it. */
        asm("" : "+r"(lo) : "r"(cmp));
        n.a = lo;
        Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)cmp);
        s32 r;
        /* matching device: store the high half after packing the low comparison. */
        asm("sq %1,%0" : "=m"(n.b) : "r"(hi), "r"(packed));
        /* matching device: reduce the mask once both stores are complete. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(packed), "m"(n.b));
        return r && EQ128(b, hi);
    }
};

struct Model {
    u8 pad[0xFC];
    void *handle;
};
struct Matrix { s128 row[4]; };
struct Value { u8 pad[0x80]; s128 vector; };
struct Node {
    struct Methods {
        void *pad[2];
        Value *(*get)(Node *, s128);
    } *vt;
};

/* Layout inferred from the time modes and successive matrix products. */
struct Object {
    u8 pad0[0x10];
    u8 field10[0x130];
    Name key;
    u8 pad160[0x3D2 - 0x160];
    u8 flagA, flagB;
    u8 pad3D4[12];
    Name mode;
    u8 pad400[0x160];
    Name source;
    u8 pad580[0x74];
    u8 active;
    u8 pad5F5[0x640 - 0x5F5];
    void **first, **second, **third;
    Model *model;
    f32 time;
    u8 pad654[12];
    u8 transform[0x70];
    Matrix local;
    u8 pad710[0x10];
    Matrix change, world;
    u8 pad7A0[0x864 - 0x7A0];
    u8 field864[12];
    Matrix output;
    s32 count;
    u8 pad8B4[16];
    void *child;
    u8 field8C8[4];
};

extern "C" {
void func_00378728(void **);
void func_0037B540(Object *, void *);
void func_00385368(void *, s32);
void *func_002716BC();
void func_00371424(void *, void *, s32);
f32 func_0037A6E4(f32 *);
f32 func_0023CAE8(void *, s32);
void func_0037A6DC(f32 *, f32);
f32 func_0023CAC8(void *, s32);
void func_0023C898(void *, f32);
void func_00268B04(Model *, f32);
s32 func_00381AB0(void *);
void *func_0023CAA4(void *, s32);
void func_0025E844(void *, f32, f32, Model *, s32, s32, Matrix *);
void func_00441F40(Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_0037A1CC(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0038302C(void *);
Node *func_0020B150(const Name *);
extern const Name D_0071B650, D_0071B670, D_0071B690;
extern const s128 D_0071B6B0;
extern f32 D_00635488;
}

static inline f32 First(s128 v)
{
    /* matching device: transfer the low word through t7. */
    register f32 f asm("t7");
    /* matching device: take the low word of the selected vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" void func_0060228C(Object *self)
{
    /* matching device: retain both empty-name stores. */
    volatile Name zero;
    Name loop, once, value;
    Matrix inverse, product;
    f32 wrapped, clamped, sampled;

    ++self->count;
    func_00378728(self->first);
    func_00378728(self->second);
    func_0037B540(self, self->field864);
    if (self->flagA && self->active)
        func_00385368(self->field10, 1);
    if (self->flagB && self->active)
        func_00371424(func_002716BC(), self->field10, 1);

    if (self->model) {
        if (self->key.nonempty(zero)) {
            void *handle = self->model->handle;
            if (self->mode.copyAndCompare(loop, D_0071B650)) {
                if (func_0037A6E4(&self->time) > func_0023CAE8(handle, 0)) {
                    f32 time = func_0037A6E4(&self->time);
                    func_0037A6DC(&wrapped, time - func_0023CAE8(handle, 0));
                    self->time = wrapped;
                }
            } else if (self->mode.copyAndCompare(once, D_0071B670)) {
                if (func_0037A6E4(&self->time) > func_0023CAE8(handle, 0)) {
                    func_0037A6DC(&clamped, func_0023CAE8(handle, 0));
                    self->time = clamped;
                }
            } else if (self->mode.copyAndCompare(value, D_0071B690) && !self->source.empty()) {
                Node *node = func_0020B150(&self->source);
                if (node) {
                    Value *v = node->vt->get(node, D_0071B6B0);
                    if (v) {
                        func_0037A6DC(&sampled, First(v->vector));
                        self->time = sampled;
                    }
                }
            }
            if (func_0023CAC8(handle, 0) != func_0037A6E4(&self->time))
                func_0023C898(handle, func_0037A6E4(&self->time));
            func_00268B04(self->model, func_0037A6E4(&self->time));
            if (func_00381AB0(self->field8C8)) {
                f32 delta = D_00635488;
                void *track = func_0023CAA4(handle, 0);
                f32 time = func_0023CAC8(handle, 0);
                func_0025E844(track, time - delta, delta, self->model, 3, 0, &self->output);
            }
        }
    }

    Matrix *local = &self->local;
    func_00378728(self->third);
    func_00441F40(&product);
    inverse = *func_00359F44(&product, &self->world);
    Matrix *base = func_0037A1CC(self->transform);
    func_00441F40(&product);
    func_00441F70(&product, base, local);
    self->world = product;
    func_00441F40(&product);
    func_00441F70(&product, &self->world, &inverse);
    self->change = product;
    if (self->child)
        func_0038302C(self->child);
}
