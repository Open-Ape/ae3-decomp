/* matching device: -mvu0-use-vf1-vf31 for the velocity and position update. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));

extern "C" u128 func_0044BD80(u128, s32, f32);

/* The two stack pairs hold references to the same vector component. */
struct Lane {
    Vec *const p;
    const s32 i;
    Lane(Vec *p, s32 i) : p(p), i(i) {}
    operator f32() const
    {
        u128 word;
        /* matching device: shift the selected component into the low word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(word) : "r"(i * 4), "r"(*p));
        f32 f;
        /* matching device: take the low word without a numeric conversion. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(word));
        return f;
    }
    void operator=(f32 f)
    {
        Vec &v = *p;
        v = (Vec)func_0044BD80((u128)v, i, f);
    }
};

/* The virtual slots and fields follow the jump constructor and its update. */
struct Child;
struct Methods {
    u8 pad[8];
    Child *(*find)(Child *, u128);
    u8 pad0C[0x24 - 0xC];
    void (*select)(Child *, s32);
    u8 pad28[4];
    void *(*model)(Child *);
    u8 pad30[0x10];
    s32 (*finish)(Child *);
};
struct Child { Methods *vt; };
struct Handle { Child *ptr; s32 generation; };
struct EnemyJumpMoveEntity {
    u8 pad[0x58];
    Handle owner;
    Vec velocity;
    u8 pad70[0x10];
    f32 gravity;
    u8 pad84[0xC];
    Vec position;
    f32 time;
};

extern "C" {
extern f32 D_00635488;
extern const u128 D_006B9BF0;
s32 EntityHandle_isValid(Handle *);
Child *func_0020B468(Handle *);
void Entity_kill(EnemyJumpMoveEntity *);
void func_00276234(void *, Vec *);

void EnemyJumpMoveEntity_update(EnemyJumpMoveEntity *self)
{
    Handle *owner = &self->owner;
    f32 dt = D_00635488;
    Vec delta = __builtin_mips5900_vmulf(15, self->velocity, dt, self->velocity);
    self->position = __builtin_mips5900_vadd(15, self->position, delta, self->position);
    Lane(&self->velocity, 1) = Lane(&self->velocity, 1) + -self->gravity * dt;
    self->time -= dt;
    if (self->time <= 0.0f) {
        if (EntityHandle_isValid(owner)) {
            Child *object = func_0020B468(owner);
            Child *child = object->vt->find(object, D_006B9BF0);
            if (child) {
                child->vt->finish(child);
                child->vt->select(child, 0);
            }
        }
        Entity_kill(self);
    }
    if (EntityHandle_isValid(owner)) {
        Child *object = func_0020B468(owner);
        Child *child = object->vt->find(object, D_006B9BF0);
        if (child)
            func_00276234(child->vt->model(child), &self->position);
    }
}
}
