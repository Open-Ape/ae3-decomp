/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU constant to construct the identity rows. */
register Vec unit asm("vf0");

static inline s32 IsZero(s128 v)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 mask = ~(u64)packed;
    s32 flag;
    /* matching device: keep the zero test separate from the name predicate. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(mask));
    return flag;
}

static inline s64 AnimZero(s128 v)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 mask = ~(u64)packed;
    s64 flag = mask == 0;
    /* matching device: issue this test during the position transform. */
    asm("" : "+r"(flag));
    return flag;
}

struct Name {
    s128 a, b;
    bool empty(s32 low) const { return low && IsZero(b); }
    bool empty() const { return IsZero(a) && IsZero(b); }
    int nonempty() const
    {
        bool empty = AnimZero(a) && IsZero(b);
        return !empty;
    }
};
struct Matrix {
    s128 x, y, z, w;
    void identity()
    {
        w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        y = m2c_ee_pcpyud(w, 0);
        x = m2c_ee_prot3w(y);
        z = m2c_ee_prot3w(x);
    }
    Vec transform(Vec point) const
    {
        Vec v = __builtin_mips5900_vmulbc(15, (Vec)x, point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)y, point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)z, point, 4, v);
        return __builtin_mips5900_vmaddbc(15, v, (Vec)w, point, 8, v);
    }
};

struct Model { u8 pad[0xFC]; void *handle; };
struct Value {
    u8 pad0[0x10];
    f32 fraction;
    u8 pad14[0x80 - 0x14];
    s128 vector;
};
struct Node {
    struct Methods {
        void *pad[2];
        Value *(*get)(Node *, s128);
    } *vt;
    u8 pad4[0x2C];
    s128 position;
};
struct Callback { void (**vt)(Callback *, s32); };
struct Listener {
    struct Methods {
        void *pad;
        Value *(*apply)(Listener *, void *);
    } *vt;
};
struct Controller {
    struct Methods {
        void (*update)(Controller *);
        void (*matrix)(Matrix *, Controller *);
    } *vt;
};

/* Inferred layout of the animated object and its spawn trigger. */
struct Object : Node {
    u8 pad40[0x18];
    Callback callback;
    u8 pad5C[0xD0 - 0x5C];
    Name animation;
    Listener *listener;
    u8 padF4[0x150 - 0xF4];
    Name trigger;
    u8 pad170[0x220 - 0x170];
    Name bone;
    u8 pad240[0x20];
    Name source;
    u8 pad280[0x30];
    Model *model;
    u8 pad2B4[12];
    u8 field2C0[0x34];
    f32 elapsed, timer;
    u8 pad2FC[4];
    Matrix local, change;
    u8 transform[0x30];
    f32 time;
    Controller *controller;
    u8 pad3B8[8];
    Matrix base;
    u8 pad400[4];
    s32 count;
    u8 pad408[4];
    u8 field40C[8];
    u8 active;
    u8 pad415[11];
    Matrix world;
    s128 output[2];
    s128 movement;
    u8 pad490[0x14];
    Node *parent;
    u8 pad4A8[0x28];
    Name spawn;
    u8 pending;
    u8 pad4F1[0x1F];
    u8 field510[0xA8];
    void *child;
};

extern "C" {
void func_0037A738(f32 *, f32);
void func_00377EE8(void *);
void func_0037B540(Object *, void *);
void func_0037F978(Matrix *, void *, const Matrix *);
Matrix *func_0037FF04(void *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_0023CDB4(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Node *func_0020B150(const Name *);
f32 func_0023CAE8(void *, s32);
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0023C898(void *, f32);
void func_005F645C(Object *);
void func_005F64C0(Object *);
void func_005F6524(Object *);
void *func_0023CAA4(void *, s32);
f32 func_0023CAC8(void *, s32);
void func_0025E844(void *, Model *, s32, s32, void *, f32, f32);
s32 func_0037E060(Value *, const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00315A0C(const Name *, s128, s128, s32, s32, s32, s32);
void func_00377EE0(Value *);
void func_0038302C(void *);
extern f32 D_00635488;
extern const f32 D_0071ACD4;
extern const s128 D_0071A7D0, D_0071A7E0, D_0071A800, D_0071ACB0;
extern const char D_0071ACC0[];
}

static inline Value *Lookup(Name *source, s32 low)
{
    if (source->empty(low))
        return 0;
    Node *node = func_0020B150(source);
    if (node)
        return node->vt->get(node, D_0071ACB0);
    return 0;
}

static inline f32 First(s128 v)
{
    /* matching device: transfer the low word through t7. */
    register f32 f asm("t7");
    /* matching device: take the low word of the selected vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" void func_005F5CC4(Object *self)
{
    Matrix product, bone, change, inverse, temp;
    /* matching device: keep both stores of the empty name. */
    volatile Name zero;
    f32 scaled, sampled, wrapped;

    Matrix *joint = &bone;
    ++self->count;
    func_0037A738(&self->elapsed, 1.0f);
    func_0037A738(&self->timer, 1.0f);
    func_00377EE8(self->field510);
    func_0037B540(self, self->field40C);
    func_0037F978(&product, self->transform, &self->local);
    Matrix *base = func_0037FF04(self->transform);
    Controller *ctrl = self->controller;
    ctrl->vt->matrix(joint, ctrl);
    func_00441F40(&product);
    func_00441F70(&product, base, joint);
    self->local = product;
    self->base = *func_0037FF04(self->transform);

    func_00441F40(&product);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    /* matching device: keep the identity Z row in t6 for both copies. */
    register s128 z asm("t6") = m2c_ee_prot3w(x);
    s128 bits = m2c_ee_ppach(0, m2c_ee_pceqw(self->bone.a, 0));
    /* matching device: invert the packed name mask in t7 before storing the Z row. */
    register u64 mask asm("t7") = ~(u64)bits;
    s32 low;
    /* matching device: keep the reduction separate from the high half test. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(mask));
    product.w = w;
    product.y = y;
    /* matching device: store X after the comparison while Z is still live. */
    asm("sq %1,%0" : "=m"(product.x) : "r"(x), "r"(z), "r"(low));
    bone.z = z;
    /* matching device: leave the final Z store for the branch delay slot. */
    asm("" : "+r"(z) : "r"(low));
    bone.w = w;
    bone.y = y;
    bone.x = x;
    product.z = z;
    if (!self->bone.empty(low)) {
        void *handle = self->model->handle;
        if (handle) {
            Matrix *matrices = func_0023CDB4(handle);
            s32 index = func_0023C168(handle, &self->bone);
            if (index >= 0)
                bone = matrices[index];
        }
    }

    Matrix *previous = &self->world;
    func_00441F40(&product);
    func_00441F70(&product, &self->local, joint);
    func_00441F40(&temp);
    inverse = *func_00359F44(&temp, previous);
    func_00441F40(&change);
    func_00441F70(&change, &product, &inverse);
    self->change = change;
    self->world = product;
    if (self->count == 1) {
        func_00441F40(&inverse);
        inverse.identity();
        temp = inverse;
        self->change = temp;
    }
    s128 old = self->position;
    Matrix *world = func_0037FF04(self->transform);
    Vec position = world->transform((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f));
    self->position = (s128)position;
    s128 delta = (s128)__builtin_mips5900_vsub(15, position, (Vec)old, position);
    self->movement = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, delta)), delta);

    zero.a = 0;
    zero.b = 0;
    if (self->animation.nonempty()) {
        void *handle = self->model->handle;
        if (!self->trigger.empty()) {
            Node *node = func_0020B150(&self->trigger);
            if (node) {
                f32 fraction = node->vt->get(node, D_0071A800)->fraction;
                func_0037A6DC(&scaled, fraction * func_0023CAE8(handle, 0));
                self->time = scaled;
            }
        } else {
            /* matching device: compute the shared low-half test in t7. */
            register s32 flag asm("t7") = IsZero(self->source.a);
            /* matching device: preserve the predicate across both name checks. */
            asm("" : "+r"(flag));
            if (!self->source.empty(flag)) {
                /* A configured source must resolve to a value. */
                Value *value = Lookup(&self->source, flag);
                func_0037A6DC(&sampled, First(value->vector));
                self->time = sampled;
            } else {
                func_0037A738(&self->time, 1.0f);
                if (func_0037A6E4(&self->time) > func_0023CAE8(handle, 0)) {
                    f32 time = func_0037A6E4(&self->time);
                    func_0037A6DC(&wrapped, time - func_0023CAE8(handle, 0));
                    self->time = wrapped;
                }
            }
        }
        func_0023C898(handle, func_0037A6E4(&self->time));
    }
    if (self->listener)
        self->listener->vt->apply(self->listener, self->field2C0);
    self->controller->vt->update(self->controller);
    if (!self->child) {
        f32 elapsed = func_0037A6E4(&self->timer);
        /* matching device: form the 0.1f threshold address in t2. */
        register const f32 *threshold asm("t2") = &D_0071ACD4;
        /* matching device: load the threshold through the computed address. */
        asm("" : "+r"(threshold));
        if (elapsed > *threshold)
            self->callback.vt[0](&self->callback, 0);
    }
    func_005F645C(self);
    func_005F64C0(self);
    func_005F6524(self);
    if (!self->animation.empty() && self->model) {
        void *handle = self->model->handle;
        if (handle && self->active) {
            f32 delta = D_00635488;
            void *track = func_0023CAA4(handle, 0);
            f32 time = func_0023CAC8(handle, 0);
            func_0025E844(track, self->model, 3, 0, self->output, time - delta, delta);
        }
    }
    if (func_0037E060(self->vt->get(self, D_0071A7D0), D_0071ACC0) && self->pending) {
        s128 forward = func_0044BD3C(0.0f, 0.0f, 1.0f, 1.0f);
        func_00315A0C(&self->spawn, self->parent->position, forward, 0, 0, 0, 0);
        Node *parent = self->parent;
        s128 key = D_0071A7E0;
        /* matching device: fetch both arguments before clearing the pending flag. */
        while (0) {}
        self->pending = 0;
        func_00377EE0(parent->vt->get(parent, key));
    }
    if (self->child)
        func_0038302C(self->child);
}
