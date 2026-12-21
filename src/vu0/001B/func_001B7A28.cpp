#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the segment endpoints, vf0 for the unit axis. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
    Matrix();
};

namespace {
/* Layout inferred from the two animation slots, joint updates and piece loop. */
struct Name { s128 lo, hi; };
struct Model;
struct Event;
struct State {
    struct Ops {
        void *pad[2];
        s32 (*kind)(State *);
        void *padC[4];
        s32 (*step)(State *, Event *, s32);
    } *ops;
};
struct Event { s32 value; State *state; };
struct Link;
struct Handler {
    struct Ops {
        u8 pad[0x40];
        s32 (*update)(Handler *, Link *);
        u8 pad44[0x24];
        s32 (*finish)(Handler *, Link *);
    } *ops;
};
struct Link { Handler *handler; u8 pad[8]; };
struct Entry { s32 index, value; };
struct Component { u8 data[0xD0]; };
struct Piece { u8 data[0x1E0]; };
struct Actor {
    u8 pad[4];
    void *owner;
    u8 pad8[0x20];
    Model *model;
    s32 index;
    Matrix transform;
    u8 pad70[0x65C];
    s32 mode;
    u8 pad6D0[0xC];
    bool active;
    u8 pad6DD[0xB];
    s32 joint;
    f32 angle;
    u8 pad6F0[0x40];
    Matrix body;
    Component components[2];
    u8 pad910[0x2C];
    Entry first[2];
    s32 selected, slot;
    u8 pad954[0x40];
    Entry second[2];
    s32 selected2, slot2;
    u8 pad9AC[0x24];
    Model *attachment;
    u8 pad9D4[0x51C];
    Link action;
    u8 padEFC[0xC];
    Model *left;
    u8 padF0C[0x14];
    Name leftName;
    u8 padF40[0x28];
    Model *right;
    u8 padF6C[0x14];
    Name rightName;
    u8 padFA0[0x20];
    Link extra[2];
    u8 pair[0x18];
    Piece pieces[20];
    u8 tail[1];
};
}

extern "C" {
extern const Name D_00735220, D_00735260, D_00735280, D_007352A0, D_007352C0, D_007352E0, D_00735300;
s32 func_00277170(Model *, s32, s32);
void func_0017D2D8(Component *);
Matrix func_00277E6C(Model *, const Name &);
Matrix *func_002764AC(Model *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_002764C8(Model *);
void func_00180438(Piece *);
void func_00180248(void *);
void func_00276500(Model *);
void func_00278014(Model *);
s32 func_00277C70(Model *, s32, Matrix *);
void func_00285F58(s128, s128, void *, f32, f32);
void func_00275F78(Model *, const Matrix &);
void func_00234FEC(s32, const Name &, const Matrix &);
void func_001BA154(void *);
}

/* matching device: inline the rotation to share the product temporary, and pack XY first. */
static inline __attribute__((always_inline)) Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 xy = m2c_ee_ppacw_bits(s, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    s128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline s128 withRadius(s128 p)
{
    /* matching device: pack W with the original Z without rebuilding XYZ. */
    s128 zw = m2c_ee_ppacw_bits(10.0f, p);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), p);
}

static inline void segment(Actor *self, Matrix &m, const Name &name, s128 offset)
{
    m = func_00277E6C(self->model, name);
    s128 start = m.row[3];
    Vec end = __builtin_mips5900_vsub(15, (Vec)start, (Vec)offset, (Vec)offset);
    func_00285F58(withRadius(start), withRadius((s128)end), self->owner, 1.0f, 0.0f);
}

/* matching device: form the byte offset before adding the table base. */
static inline s32 entryValue(const Entry *entries, s32 index)
{
    const u8 *base = (const u8 *)entries;
    return ((const Entry *)(base + ((u32)index << 3)))->value;
}

extern "C" s32 func_001B7A28(Actor *self, Event *event)
{
    event->state->ops->step(event->state, event, event->value);
    {
        s32 slot = self->slot;
        func_00277170(self->model, slot, entryValue(self->first, self->selected));
    }
    if (self->mode == 1) {
        s32 slot = self->slot2;
        func_00277170(self->model, slot, entryValue(self->second, self->selected2));
    }

    for (s32 i = 0; i < 2; ++i)
        func_0017D2D8(&self->components[i]);
    self->body = func_00277E6C(self->model, D_00735220);
    Matrix *base = func_002764AC(self->model);
    /* matching device: scale the joint index before adding the matrix base. */
    Matrix *joint = (Matrix *)(((u32)self->joint << 6) + (u32)base);
    *joint = rotationZ(self->angle) * base[self->joint];
    func_002764C8(self->model);

    if (event->state->ops->kind(event->state) == 5) {
        for (s32 i = 0; i < 20; ++i)
            func_00180438(&self->pieces[i]);
        func_00180248(self->tail);
        func_00276500(self->model);
    }
    func_00278014(self->model);
    func_00277C70(self->model, self->index, &self->transform);
    if (self->active) {
        Matrix m;
        /* matching device: masked writes define XZW and then Y before scaling. */
        Vec up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        Vec offset = __builtin_mips5900_vmulf(15, up, 10.0f, up);
        segment(self, m, D_00735260, (s128)offset);
        segment(self, m, D_00735280, (s128)offset);
        segment(self, m, D_007352A0, (s128)offset);
        segment(self, m, D_007352C0, (s128)offset);
    }
    func_00275F78(self->attachment, func_00277E6C(self->model, D_00735300));
    self->action.handler->ops->finish(self->action.handler, &self->action);
    for (s32 i = 0; i < 2; ++i) {
        Link *part = &self->extra[i];
        part->handler->ops->update(part->handler, part);
    }
    if (self->active) {
        Matrix m;
        Name name;
        m = func_00277E6C(self->model, D_007352E0);
        if (self->left)
            func_00275F78(self->left, m);
        s128 lo = self->leftName.lo;
        s128 hi = self->leftName.hi;
        s32 id = 2;
        /* matching device: prepare the ID before the two pointer arguments. */
        asm("" : "+r"(id), "+r"(lo) : "r"(&name) : "a1");
        /* matching device: hold both halves until the destination is in a1. */
        register const Name *dst asm("a1") = &name;
        asm("" : "+r"(lo), "+r"(hi) : "r"(dst));
        name.lo = lo;
        name.hi = hi;
        func_00234FEC(id, *dst, m);

        m = func_00277E6C(self->attachment, D_007352E0);
        if (self->right)
            func_00275F78(self->right, m);
        name = self->rightName;
        func_00234FEC(2, name, m);
    }
    func_001BA154(self->pair);
    return 0;
}
