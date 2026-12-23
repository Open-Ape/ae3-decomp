/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector type. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts and names are inferred from the animation timer, the aim pose and the joint and effect names. */
union Name {
    struct { s128 lo, hi; } part;
    char text[32];
};
struct NameData { s128 lo, hi; };
struct Matrix { s128 row[4]; };
struct Pose { Matrix arm, neck; s128 dir; };
struct Model { u8 pad[0x50]; s128 dir; };
struct Actor { void *vt; s32 id; u8 pad8[0xC]; Model *model; };
struct Param {
    u8 pad[0x60];
    NameData animation;
    u8 pad80[0x20];
    NameData bone, effect;
    f32 rate, count, padE8, spread;
};
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x10];
    Param *param;
    u8 homing;
    u8 pad1D[3];
    f32 begin, end;
    u8 pad28[0x28];
    s128 target;
    f32 length, timer;
    s32 shots;
};

}

extern "C" {
extern const NameData D_00708D90, D_00708DB0;
extern f32 D_00635488;
s32 func_00276B68(Model *, const NameData *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
void func_00277118(Model *, s32, f32);
s32 func_00318304(Actor *);
Matrix func_00277E6C(Model *, const NameData *);
Pose func_00314640(Model *, s128, s128, f32);
s32 func_003181E8(const NameData *);
void func_0030FDCC(Actor *, const NameData *, const Matrix *);
s128 func_00317CEC(s128, f32);
void *ParalyzerEntity_create(NameData *, const NameData *, s128, s128, s32);
void *BulletEntity_006AEAB8_create(NameData *, const NameData *, s128, s128, s32);
}

/* The stores go through a union with the text, so they stay behind the loads of the call's arguments. */
static inline void clear(NameData &name)
{
    ((Name *)&name)->part.lo = 0;
    ((Name *)&name)->part.hi = 0;
}

extern "C" s32 func_0057D8B4(Action *self)
{
    f32 zero = 0.0f;
    Actor *actor = self->actor;
    Model *model = actor->model;

    if (self->timer < zero) {
        if (func_00276B68(model, &self->param->animation, 1, 0, zero))
            func_002767F4(model);
        self->length = func_002773D4(model, 0, 0);
        func_00277118(model, 0, self->param->rate);
        self->timer = zero;
    }
    self->timer += D_00635488 * self->param->rate;
    if (self->length <= self->timer)
        return 2;

    s128 facing = model->dir;
    Pose pose = func_00314640(model, self->target, facing, 1.0f);
    s32 aimed = func_003181E8(&self->param->bone);
    if (aimed) {
        NameData name;
        name = D_00708D90;
        func_0030FDCC(actor, &name, &pose.arm);
        name = D_00708DB0;
        func_0030FDCC(actor, &name, &pose.neck);
    }
    if (self->end > self->timer) {
        if (self->shots < self->param->count * (self->timer - self->begin) / (self->end - self->begin)) {
            if (func_00318304(actor)) {
                Matrix m = func_00277E6C(model, &self->param->bone);
                s128 point = m.row[3];
                s128 dir = func_00317CEC(aimed ? pose.dir : m.row[2], self->param->spread * 0.0174532905f);
                if (self->homing) {
                    NameData name;
                    s32 id = actor->id;
                    clear(name);
                    ParalyzerEntity_create(&name, &self->param->effect, point, dir, id);
                } else {
                    NameData name;
                    s32 id = actor->id;
                    clear(name);
                    BulletEntity_006AEAB8_create(&name, &self->param->effect, point, dir, id);
                }
            }
            self->shots++;
        }
    }
    return 0;
}
