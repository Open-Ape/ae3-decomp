/* matching device: -mvu0-use-vf1-vf31 for the constant vector vf0. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    Pair x, y, z;
    Vec pos;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; pos = m.pos; }
};

/* Layouts inferred from the joint selections, the piece array and the attached channels. */
struct Model { u8 pad[0x40]; s128 position; };
struct Entry { s32 value, other; };
struct State {
    virtual void slot0();
    virtual void slot1();
    virtual s32 get();
};
struct Event { s32 value; State *state; };
struct Link;
struct Child {
    struct Ops {
        u8 pad[0x40];
        s32 (*update)(Child *, Link *);
    } *ops;
};
struct Link { Child *child; };
struct Piece { u8 data[0x1E0]; };
struct Trail {
    u8 pad0[0x10];
    Vec position;
    u8 pad20[8];
    bool active;
    u8 pad29[7];
};
struct Actor {
    void *unused;
    void *parent;
    u8 pad8[0x1C];
    Model *model;
    s32 index;
    u8 pad2C[4];
    Matrix transform;
    u8 pad70[0x691];
    bool attached;
    u8 pad702[0xE];
    u8 joint[0x100];
    Entry first[1];
    u8 pad818[4];
    s32 firstIndex, firstSlot;
    u8 pad824[0x44];
    Entry second[1];
    u8 pad870[4];
    s32 secondIndex, secondSlot;
    u8 pad87C[0x34];
    Link link;
    u8 pad8B4[0x14];
    Model *attachment;
    u8 pad8CC[0x2A4];
    Name name;
    u8 padB90[0x30];
    Trail trail;
    Piece pieces[7];
    u8 base[0x34];
    s32 loopA, loopB, loopC;
};

extern "C" {
extern const Name D_00734B30;
s32 Puppet_replaceTextureNumber(Model *, s32, s32);
void Zenmai_preDraw(void *);
void Puppet_onLocalMatricesChanged(Model *);
void LoosePart_preDraw(Piece *);
void NodeFilter_apply(void *);
void Puppet_onNodeMatricesChanged(Model *);
void Puppet_preDraw(Model *);
s32 Puppet_getMarkMatrix(Model *, s32, Matrix *);
Matrix Puppet_markMatrixByName(Model *, const Name &);
void Puppet_setMatrix(Model *, const Matrix *);
void transmitters_add(s32, const Name *, const Matrix *);
void enemy_MonkeyUfoLaser_preDraw(Trail *);
void Matrix_construct(Matrix *);
void enemyEffect_updateMatrix(void *, const Matrix *);
void collision_addSphere(s32, Vec, f32, void *, s32);
void enemySound_keepAlive(void *, const s128 *, f32);
}

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.pos = (Vec)r3;
    m.x = (Pair)r0;
    m.y = r1;
    m.z = (Pair)r2;
    return Matrix(m);
}

static inline Vec WithW(Vec v, f32 w)
{
    Words zw;
    /* matching device: insert W next to the unchanged Z lane. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

/* matching device: scale the index as unsigned and add the object base first. */
static inline s32 selected(const Actor *self, s32 index, u32 base)
{
    u32 offset = (u32)index * sizeof(Entry);
    return ((const Entry *)((u32)self + offset + base))->value;
}

/* Prepares the UFO puppet, textures, loose parts, rider and laser for drawing and registers a collision sphere at an
 * active beam's endpoint. */
extern "C" s32 enemy_MonkeyUfo_preDraw(Actor *self, Event *event)
{
    s32 index = self->firstIndex;
    s32 slot = self->firstSlot;
    Puppet_replaceTextureNumber(self->model, slot, selected(self, index, 0x810));
    Puppet_replaceTextureNumber(self->model, self->secondSlot, selected(self, self->secondIndex, 0x868));
    Zenmai_preDraw(self->joint);
    Puppet_onLocalMatricesChanged(self->model);
    if (event->state->get() == 4) {
        for (s32 i = 0; i < 7; ++i)
            LoosePart_preDraw(&self->pieces[i]);
        NodeFilter_apply(self->base);
        Puppet_onNodeMatricesChanged(self->model);
    }
    Puppet_preDraw(self->model);
    Puppet_getMarkMatrix(self->model, self->index, &self->transform);
    if (self->attached) {
        self->link.child->ops->update(self->link.child, &self->link);
        Matrix m = Puppet_markMatrixByName(self->model, D_00734B30);
        if (self->attachment)
            Puppet_setMatrix(self->attachment, &m);
        Name name = self->name;
        transmitters_add(2, &name, &m);
    }
    enemy_MonkeyUfoLaser_preDraw(&self->trail);
    if (self->trail.active) {
        Matrix m = Identity();
        m.pos = WithW(self->trail.position, 1.0f);
        enemyEffect_updateMatrix(&self->loopA, &m);
        enemyEffect_updateMatrix(&self->loopB, &m);
        collision_addSphere(1, self->trail.position, 5.0f, self->parent, 0);
    }
    s128 pos = self->model->position;
    enemySound_keepAlive(&self->loopC, &pos, 1.0f);
    return 0;
}
