/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the EE schedule and register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" void Matrix_construct(Matrix *);

static inline Matrix Translate(v4sf t)
{
    Matrix m;
    Matrix_construct(&m);
    /* the two masked moves below define all four lanes */
    v4sf w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

struct Name { u128 lo, hi; };
struct Model { u8 pad[0xFC]; void *animator; };
struct Owner { Model *model; };
struct Basis { v4sf x, y, z, w; };
struct Actor { u8 pad[0x690]; Basis basis; };
struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x64];
    Actor *actor;
    u8 pad70[0x20];
    v4sf offset;
    Matrix out;
};

extern "C" {
void PlayerBody_putOnJoint(Actor *, Owner *, s32);
Matrix *ModelNode_getMatrix(Owner *);
void ModelNode_setMatrix(Owner *, Matrix *);
Matrix *Animator_getModelMtxArray(void *);
void Octaword_fromText(Name *, const char *);
s32 Animator_findNode(void *, const Name *);
extern const char D_0070F658[];
}

static inline v4sf Transform(Actor *actor, v4sf pos)
{
    v4sf v = __builtin_mips5900_vmulbc(15, actor->basis.x, pos, 1, actor->basis.x);
    v = __builtin_mips5900_vmaddbc(15, v, actor->basis.y, pos, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, actor->basis.z, pos, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, actor->basis.w, vz, 8, v);
}

/* Puts the water net on a joint of the player with a small offset and notes where its net joint is in the world. */
extern "C" void WaterNet_attach(State *self)
{
    Owner *owner = self->owner;
    PlayerBody_putOnJoint(self->actor, owner, 8);
    Matrix m;
    Matrix *src = ModelNode_getMatrix(owner);
    __builtin_memcpy(&m, src, 3 * sizeof(v4si));
    m.w = src->w;
    m.w = __builtin_mips5900_vadd(15, m.w, self->offset, m.w);
    ModelNode_setMatrix(owner, &m);
    void *animator = self->owner->model->animator;
    Matrix *matrices = Animator_getModelMtxArray(animator);
    Actor *actor = self->actor;
    Name name;
    Octaword_fromText(&name, D_0070F658);
    Matrix *p = matrices + Animator_findNode(animator, &name);
    v4sf point = Transform(actor, p->w);
    /* The point stays a vector across the constructor call inside Translate: the only register that keeps
       128 bits over a call is a saved general register, so reload moves it out (qmfc2) and back (qmtc2). */
    Matrix t = Translate(point);
    self->out.x = t.x;
    self->out.y = t.y;
    self->out.z = t.z;
    self->out.w = t.w;
}
