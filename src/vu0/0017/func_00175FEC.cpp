/* matching device: -mvu0-use-vf1-vf31 for the normalized joint and scale matrices. */
#include "common.h"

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
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x6A0 - 0xC];
    Packed matrix;
    bool active;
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
extern u8 D_006354E9, D_006354E0;
extern const Name D_006CE750;
s32 EntityHandle_isValid(Handle *);
Part *getPlayer();
void *EntityHandle_assign(Handle *, Part *);
Part *func_0020B468(Handle *);
s128 func_00235940(Part *, s128);
Matrix func_00277E6C(Body *, const Name &);
s32 func_00267F8C(void *, const Matrix *);
Matrix *func_0020CAB0(Matrix *, Part *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00275F78(Body *, const Matrix *);
void func_00174BC0(Self *);
void func_00278014(Body *);
s32 func_00277C70(Body *, s32, Packed *);
void func_00276234(Body *, s128 *);
s32 func_00275F00(Body *, u8, u8);
void func_00285E60(Packed *, f32, f32);
void func_00285774(s32, s128, f32, s32, s32);
void func_00186C1C(Walker *);
Matrix *func_00275FF8(Body *);
s32 func_0018C1CC(s32 *, Vec *, f32);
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
    if (D_006354E9)
        flag = !D_006354E0;
    return flag;
}

extern "C" s32 func_00175FEC(Self *self, Context *ctx)
{
    struct {
        Matrix world;
        Name name;
        Matrix local, scale;
        union { Matrix scratch; Packed copy; };
    } frame;

    if (!EntityHandle_isValid(&self->actor->track)) {
        Part *part = getPlayer();
        EntityHandle_assign(&self->actor->track, part);
    }
    if (EntityHandle_isValid(&self->actor->track)) {
        Actor *actor = self->actor;
        actor->target = func_00235940(actor->track.ptr, actor->body->position);
        Actor *next = self->actor;
        next->center = func_0020B468(&next->track)->position;
    }

    ctx->listener->vt->notify(ctx->listener, ctx, ctx->data);
    Actor *start = self->actor;
    if (start->joint) {
        frame.name = D_006CE750;
        /* matching device: finish the joint name before passing the body. */
        asm("" : "+r"(start) : "m"(frame.name));
        new (&frame.world) Matrix(func_00277E6C(start->body, frame.name));
        frame.world.x = normalize(frame.world.x);
        frame.world.y = normalize(frame.world.y);
        Vec last = normalize(frame.world.z);
        void *joint = self->actor->joint;
        /* matching device: leave the last row store in the call delay slot. */
        asm("" : "+r"(joint) : "j"(last));
        frame.world.z = last;
        func_00267F8C(joint, &frame.world);
    }

    Actor *actor = self->actor;
    if (actor->anchor) {
        actor->anchor->position = actor->axis;
        func_0020CAB0(&frame.local, actor->anchor);
        s128 scale = self->actor->body->scale;
        func_00441F40(&frame.scratch);
        Vec v = (Vec)scale;
        frame.scale.w = unit;
        frame.scratch.w = unit;
        frame.scratch.x = __builtin_mips5900_vsub(14, v, v, v);
        frame.scratch.y = __builtin_mips5900_vsub(13, v, v, v);
        frame.scratch.z = __builtin_mips5900_vsub(11, v, v, v);
        frame.scale.x = frame.scratch.x;
        frame.scale.y = frame.scratch.y;
        frame.scale.z = frame.scratch.z;
        func_00441F40(&frame.world);
        Matrix *out = &frame.world;
        Matrix *local = &frame.local;
        /* matching device: set up the destination before the two factors. */
        asm("" : "+r"(out), "+r"(local));
        func_00441F70(out, local, &frame.scale);
        func_00275F78(self->actor->body, &frame.world);
    }

    func_00174BC0(self);
    func_00278014(self->actor->body);
    func_00277C70(self->actor->body, self->actor->index, &self->actor->transform);
    if (self->actor->anchor)
        func_00276234(self->actor->body, &self->actor->transform.w);
    if (self->active && func_00275F00(self->actor->body, 1, 0)) {
        frame.copy = self->matrix;
        func_00285E60(&frame.copy, 6.0f, 1.0f);
    }
    func_00285774(1, self->actor->transform.w, 10.0f, self->actor->id, 0);
    if (enabled())
        func_00186C1C(self->actor->walker);
    Matrix *matrix = func_00275FF8(self->actor->body);
    func_0018C1CC(&self->actor->channel, &matrix->w, 1.0f);
    return 0;
}
