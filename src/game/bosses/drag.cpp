/*
 * boss_Drag: pushes the player (or another object) away from a boss, or puts him somewhere. The header explains it.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/drag.h"
#include "game/bosses/boss_matrix.h"

/* The part "force" of an object. */
struct ForcePart {
    virtual void move(const TranslationMatrix &way, s32); /* 0x00: moves the object by the way of the matrix */
};

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern const u128 D_006BA720;           /* "force" */
extern const void *Entity_vtable[], *boss_Drag_vtable[];
void _ZdlPv(void *);
void Entity_kill(boss_Drag *self);

void boss_Drag_preDraw(boss_Drag *)
{
}
}

/* A matrix that only moves. matching device: translationMatrix() of boss_matrix.h without the statement that reserves w. */
static inline TranslationMatrix wayMatrix(VuFloats way)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, way, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(one, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (VuDoublewords)x;
    m.y = y;
    m.z = (VuDoublewords)z;
    return TranslationMatrix(m);
}

static inline void moveTarget(EntityHandle *target, const TranslationMatrix &way)
{
    Entity *object = EntityHandle_get(target);
    ForcePart *part = (ForcePart *)object->query(D_006BA720);
    part->move(way, 1);
}

extern "C" {

/* One frame. The time is counted first: at its end the object removes itself without another push. While it pushes, the
 * velocity loses in each frame the part that this frame has of the time left, so it falls evenly to 0. */
void boss_Drag_interact(boss_Drag *self)
{
    f32 frameTime = game_pictureTime;
    if (self->time > 0.0f) {
        self->time -= frameTime;
        if (self->time < 0.0f) {
            Entity_kill(self);
            return;
        }
    } else if (self->time != 0.0f) {
        Entity_kill(self);
        return;
    }
    switch (self->mode) {
    case DRAG_PUSH: {
        VuFloats loss = __builtin_mips5900_vmulf(15, self->velocity, 1.0f / self->time, self->velocity);
        loss = __builtin_mips5900_vmulf(15, loss, frameTime, loss);
        self->velocity = __builtin_mips5900_vsub(15, self->velocity, loss, self->velocity);
        VuFloats way = __builtin_mips5900_vmulf(15, self->velocity, game_pictureTime, self->velocity);
        const TranslationMatrix &matrix = wayMatrix(way);
        moveTarget(&self->target, matrix);
        break;
    }
    case DRAG_PLACE: {
        /* matching device: reads the destination as an integer, so that it stays in a general register. */
        u128 destination = *(u128 *)&self->destination;
        EntityHandle *target = &self->target;
        Entity *object = EntityHandle_get(target);
        /* the last operand only fills unused elements; all four are written */
        VuFloats way;
        way = __builtin_mips5900_vsub(15, (VuFloats)destination, object->position, way);
        moveTarget(target, wayMatrix(way));
        Entity_kill(self);
        break;
    }
    }
}

void boss_Drag_destruct(boss_Drag *self)
{
    *(const void ***)self = boss_Drag_vtable;
    EntityHandle_destruct(&self->target);
    *(const void ***)self = Entity_vtable;
}

void boss_Drag_delete(boss_Drag *self)
{
    *(const void ***)self = boss_Drag_vtable;
    EntityHandle_destruct(&self->target);
    *(const void ***)self = Entity_vtable;
    _ZdlPv(self);
}
}
