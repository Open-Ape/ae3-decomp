/* matching device: -mvu0-use-vf1-vf31 for the normalized joint and scale matrices. */
#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

/* Layouts inferred from the matrix products, joint lookup and position copies. */
struct Matrix { Vec x, y, z, w; };
struct Packed { s128 x, y, z, w; };
struct Name { s128 lo, hi; };
struct Body { u8 pad[0x40]; s128 position; u8 pad50[0x30]; s128 scale; };
struct Part { u8 pad[0x30]; s128 position; };
struct Handle { Part *ptr; s32 generation; };
struct Walker;
struct Actor {
    void *vt;
    s32 id;
    u8 pad08[0xC];
    Body *body;
    u8 pad18[0x34];
    Walker *walker;
    u8 pad50[0x15C - 0x50];
    void *joint;
    u8 pad160[8];
    Handle track;
    u8 pad170[0x30];
    s128 target;
    u8 pad1B0[0x30];
    s128 center;
    s32 index;
    u8 pad1F4[12];
    Packed transform;
    s128 axis;
    u8 pad250[0x24];
    s32 channel;
    u8 pad278[0x8C8 - 0x278];
    Part *anchor;
};
struct Context;
struct Listener;
struct Methods {
    u8 pad[0x1C];
    s32 (*notify)(Listener *, Context *, void *);
};
struct Listener { Methods *vt; };
struct Context { void *data; Listener *listener; };

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern u8 preference_enemy_debug, preference_hideAll;
extern const Name D_006CE750;
s32 EntityHandle_isValid(Handle *);
Part *getPlayer();
void *EntityHandle_assign(Handle *, Part *);
Part *EntityHandle_get(Handle *);
s128 entity_getNearestTargetPoint(Part *, s128);
Matrix Puppet_markMatrixByName(Body *, const Name &);
s32 Model_setMatrix(void *, const Matrix *);
Matrix *Debris_getMatrix(Matrix *, Part *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s32 Puppet_setMatrix(Body *, const Matrix *);
void GroundBehavior_preDrawComponents(GroundBehavior *);
void Puppet_preDraw(Body *);
s32 Puppet_getMarkMatrix(Body *, s32, Packed *);
void Puppet_setPosition(Body *, s128 *);
s32 Puppet_isDrawn(Body *, u8, u8);
void shadow_addAt(Packed *, f32, f32);
void collision_addSphere(s32, s128, f32, s32, s32);
void NavWalker_draw(Walker *);
Matrix *Puppet_getMatrix(Body *);
s32 enemySound_keepAlive(s32 *, Vec *, f32);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline bool enabled()
{
    bool flag = false;
    if (preference_enemy_debug)
        flag = !preference_hideAll;
    return flag;
}

/* Before drawing, refreshes target and attachment transforms, prepares the puppet, registers its collision sphere and
 * adds a shadow when appropriate. */
extern "C" s32 GroundBehavior_preDraw(GroundBehavior *self, Context *ctx)
{
    struct {
        Matrix world;
        Name name;
        Matrix local, scale;
        union { Matrix scratch; Packed copy; };
    } frame;

    if (!EntityHandle_isValid(&((Actor *)self->actor)->track)) {
        Part *part = getPlayer();
        EntityHandle_assign(&((Actor *)self->actor)->track, part);
    }
    if (EntityHandle_isValid(&((Actor *)self->actor)->track)) {
        Actor *actor = (Actor *)self->actor;
        actor->target = entity_getNearestTargetPoint(actor->track.ptr, actor->body->position);
        Actor *next = (Actor *)self->actor;
        next->center = EntityHandle_get(&next->track)->position;
    }

    ctx->listener->vt->notify(ctx->listener, ctx, ctx->data);
    Actor *start = (Actor *)self->actor;
    if (start->joint) {
        frame.name = D_006CE750;
        /* matching device: finish the joint name before passing the body. */
        asm("" : "+r"(start) : "m"(frame.name));
        new (&frame.world) Matrix(Puppet_markMatrixByName(start->body, frame.name));
        frame.world.x = normalize(frame.world.x);
        frame.world.y = normalize(frame.world.y);
        Vec last = normalize(frame.world.z);
        void *joint = ((Actor *)self->actor)->joint;
        /* matching device: leave the last row store in the call delay slot. */
        asm("" : "+r"(joint) : "j"(last));
        frame.world.z = last;
        Model_setMatrix(joint, &frame.world);
    }

    Actor *actor = (Actor *)self->actor;
    if (actor->anchor) {
        actor->anchor->position = actor->axis;
        Debris_getMatrix(&frame.local, actor->anchor);
        s128 scale = ((Actor *)self->actor)->body->scale;
        Matrix_construct(&frame.scratch);
        Vec v = (Vec)scale;
        frame.scale.w = unit;
        frame.scratch.w = unit;
        frame.scratch.x = __builtin_mips5900_vsub(14, v, v, v);
        frame.scratch.y = __builtin_mips5900_vsub(13, v, v, v);
        frame.scratch.z = __builtin_mips5900_vsub(11, v, v, v);
        frame.scale.x = frame.scratch.x;
        frame.scale.y = frame.scratch.y;
        frame.scale.z = frame.scratch.z;
        Matrix_construct(&frame.world);
        Matrix *out = &frame.world;
        Matrix *local = &frame.local;
        /* matching device: set up the destination before the two factors. */
        asm("" : "+r"(out), "+r"(local));
        Matrix_multiply(out, local, &frame.scale);
        Puppet_setMatrix(((Actor *)self->actor)->body, &frame.world);
    }

    GroundBehavior_preDrawComponents(self);
    Puppet_preDraw(((Actor *)self->actor)->body);
    Puppet_getMarkMatrix(((Actor *)self->actor)->body, ((Actor *)self->actor)->index, &((Actor *)self->actor)->transform);
    if (((Actor *)self->actor)->anchor)
        Puppet_setPosition(((Actor *)self->actor)->body, &((Actor *)self->actor)->transform.w);
    if (*(bool *)&self->z6E0 && Puppet_isDrawn(((Actor *)self->actor)->body, 1, 0)) {
        frame.copy = *(Packed *)&self->contact;
        shadow_addAt(&frame.copy, 6.0f, 1.0f);
    }
    collision_addSphere(1, ((Actor *)self->actor)->transform.w, 10.0f, ((Actor *)self->actor)->id, 0);
    if (enabled())
        NavWalker_draw(((Actor *)self->actor)->walker);
    Matrix *matrix = Puppet_getMatrix(((Actor *)self->actor)->body);
    enemySound_keepAlive(&((Actor *)self->actor)->channel, &matrix->w, 1.0f);
    return 0;
}
