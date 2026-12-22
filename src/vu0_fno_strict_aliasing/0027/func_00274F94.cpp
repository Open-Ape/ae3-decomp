/* matching device: -mvu0-use-vf1-vf31 enables the VU0 constant, and -fno-strict-aliasing keeps the name loads after
   the field stores. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef unsigned int size_t;

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

/* 1 when two quadwords are equal. */
/* matching device: reduce the packed equality mask in two instructions. */
static inline s32 Equal(s128 a, s128 b)
{
    s32 equal;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1"
        : "=r"(equal)
        : "r"(__builtin_mips5900_pceqw((m2c_ee_v4si)a, (m2c_ee_v4si)b)));
    return equal;
}

struct Name {
    s128 lo, hi;
    bool empty() const
    {
        bool result = false;
        if (Equal(lo, 0))
            result = Equal(hi, 0) != 0;
        return result;
    }
};

struct Matrix { Vec x, y, z, w; };

/* Layouts inferred from the field accesses below. */
struct Model { u8 pad[0x20]; u64 mask; u8 pad28[0xD4]; void *skeleton; };
struct Owner { u8 pad[0x48]; s32 layer; };
struct Node;
struct Group;

struct Control {
    u8 pad[0xC];
    u8 nodes[0x48];
    Control(Group *) throw();
};

struct Layer {
    s32 unk0, unk4, unk8, unkC;
    void *history;
    s32 unk14;
    u8 unk18, unk19, unk1A;
    f32 weight, target;
    s32 unk24;
    f32 unk28;
    s32 unk2C;
    f32 unk30, unk34;
    s32 index;
    f32 blend;
    s32 unk40;
    u8 unk44, unk45, unk46, unk47, unk48, unk49;
};

struct Node {
    u8 pad0[8];
    u8 enabled;
    Owner *owner;
    void *unk10;
    Control *control;
    Group *group;
    Model *model;
    s32 unk20, unk24;
    Vec offset;
    s128 position, front;
    s128 unk60;
    s128 up, scale;
    u8 update;
    s32 unk94, lod;
    f32 weight;
    u8 active, transform, registerOwner;
    s32 arg1, arg2;
    u8 emit, useJoint;
    f32 size, alpha;
    s32 joint;
    u8 unkBC;
    s32 unkC0, unkC4;
    f32 unkC8;
    u8 unkCC;
    void *list;
    s32 visible;
    Layer layers[2];
    s32 unk170;
    u8 unk174, unk175, unk176;
};

/* A layer addressed from the start of its node, so all the offsets are relative to the node. */
struct NodeLayer { u8 pad[0xD8]; Layer l; };
static inline NodeLayer *at(Node *n, s32 i) { return (NodeLayer *)(i * (s32)sizeof(Layer) + (s32)n); }

extern "C" {
void *func_00281870() throw();
Group *func_0028197C(void *, const Name *) throw();
Control *func_00274EE8(Group *) throw();
void func_00274D28(void *, Group *) throw();
void func_00519670(void *, Node *) throw();
void func_0027728C(Node *, s32) throw();
Matrix func_002746E0(s128 *, s128 *, s128 *, s128 *, Vec *) throw();
Model *func_0027F8CC(Group *, s32, const Matrix &, s32) throw();
Model *func_0027FD74(Group *, s32, const Name *, const Matrix &, s32) throw();
void func_002799B8(void *, Group *) throw();
void func_0023C3D8(void *, const Name *) throw();
void func_0023C860(void *, s32, f32) throw();
void func_0023D90C(void *) throw();
s32 func_0023CAA4(void *, s32) throw();
}
void *operator new(size_t);
inline Control::Control(Group *g) throw() { func_00274D28(this, g); }

/* The vector with its Y word replaced. */
static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert Y next to X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* Sets up a node: finds its group and control, builds the start transform, creates the model and resets both
   animation layers. */
extern "C" void func_00274F94(Node *self, Owner *owner, const Name *name, s128 position, s128 front, s32 kind,
                              const Name *variant, const Name *motion)
{
    self->enabled = 1;
    self->owner = owner;
    self->group = func_0028197C(func_00281870(), name);
    Control *control = func_00274EE8(self->group);
    if (!control)
        control = new Control(self->group);
    func_00519670(control->nodes, self);
    self->control = control;
    self->lod = -1;
    self->update = 0;
    func_0027728C(self, 0);
    self->position = position;
    self->front = front;
    self->up = SetY(0, 1.0f);
    self->scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    self->weight = 1.0f;
    self->unk20 = 0;
    self->unk10 = 0;
    self->unk24 = 0;
    self->offset = unit;
    /* matching device: shared addresses, taken before the variant is tested. */
    Vec *o = &self->offset;
    s128 *p = &self->position;
    s128 *f = &self->front;
    s128 *u = &self->up;
    s128 *k = &self->scale;
    if (variant->empty())
        self->model = func_0027F8CC(self->group, kind, func_002746E0(p, f, u, k, o), 0);
    else
        self->model = func_0027FD74(self->group, kind, variant, func_002746E0(p, f, u, k, o), 0);
    if (owner)
        self->model->mask = (u64)1 << owner->layer;
    func_002799B8(self->list, self->group);
    bool moving = !motion->empty();
    if (moving) {
        func_0023C3D8(self->model->skeleton, motion);
        func_0023C860(self->model->skeleton, 1, 0.0f);
    }
    for (s32 i = 0; i < 2; i++) {
        at(self, i)->l.unk18 = 1;
        at(self, i)->l.unk4 = 0;
        at(self, i)->l.unk0 = 0;
        at(self, i)->l.unkC = 0;
        at(self, i)->l.unk8 = 0;
        func_0023D90C(at(self, i)->l.history);
        at(self, i)->l.weight = 1.0f;
        if (moving) {
            at(self, i)->l.target = 1.0f;
            at(self, i)->l.unk45 = 0;
        } else {
            at(self, i)->l.target = 1.0f;
            at(self, i)->l.unk45 = 1;
        }
        at(self, i)->l.unk14 = 0;
        if ((u32)i < 2)
            at(self, i)->l.blend = 0.083333f;
        at(self, i)->l.unk44 = 0;
        at(self, i)->l.unk46 = 0;
        at(self, i)->l.unk47 = 0;
        at(self, i)->l.unk19 = 0;
        at(self, i)->l.unk1A = 0;
        at(self, i)->l.unk49 = 1;
        at(self, i)->l.unk24 = -1;
        at(self, i)->l.unk34 = at(self, i)->l.unk28 = at(self, i)->l.unk30 = 0.0f;
        at(self, i)->l.index = i * 2;
        at(self, i)->l.unk2C = -1;
    }
    self->layers[0].unk24 = func_0023CAA4(self->model->skeleton, 0);
    self->size = 6.0f;
    self->alpha = 20.0f;
    self->unkC8 = 1.5707961f;
    self->unk170 = 1;
    self->unk174 = 0;
    self->unkC0 = 3;
    self->active = 1;
    self->transform = 1;
    self->registerOwner = 1;
    self->arg2 = 0;
    self->arg1 = -1;
    self->joint = -1;
    self->emit = 1;
    self->useJoint = 0;
    self->unkCC = 0;
    self->unkBC = 0;
    self->unk175 = 0;
    self->visible = 2;
    self->unk176 = 1;
}
