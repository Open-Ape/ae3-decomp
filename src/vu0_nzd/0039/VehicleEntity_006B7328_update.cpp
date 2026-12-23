#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the target offset in the VU. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the update calls, the seven effect parts and the timers. */
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};
struct Name { s128 lo, hi; };
struct Part {
    u8 pad[0x68];
    s32 state, previous;
};
struct Target {
    struct VTable {
        u8 pad[12];
        s32 (*lookup)(Target *, s128, Matrix *);
    } *vt;
    u8 pad4[0x2C];
    Vec position;
};
struct Spark { u8 pad[0x40]; f32 distance; };
struct Model {
    u8 pad[0xA2];
    bool active;
    u8 padA3[9];
    bool shaking;
};
struct Params {
    u8 pad0[0x20];
    bool raised;
    u8 pad21[7];
    bool tracked, placed;
    s128 position;
    u8 pad40[0x400];
};
struct Motion {
    Vec direction, position;
    u8 pad20[0xE4];
    f32 speed, range;
};
struct VehicleEntity_006B7328 {
    u8 pad0[0x60];
    f32 health, maximum;
    u8 pad68[0x2A8];
    u8 params[0x444];
    u8 shake[0x1C];
    u8 fade[0x10];
    s128 fadePosition;
    u8 pad790[0x10];
    u8 blink[0x20];
    Motion motion;
    Model *model;
    bool active;
    u8 pad8D5[0xB];
    u8 first[0x40], second[0x40];
    void *camera;
    f32 field964;
    s32 state;
    u32 frames;
    u8 pad970[0x18];
    f32 charge;
    u8 pad98C[0xC];
    Spark *spark;
    u8 pad99C[4];
    Target *target;
    u8 pad9A4[0xAC];
    f32 deadTime;
    s32 countdown;
    u8 padA58[8];
    Part parts[7];
};

extern "C" {
extern f32 D_00635488;
extern const Name D_0071F260;
extern const s128 D_0071F280;
void func_003A6AF0(VehicleEntity_006B7328 *);
void func_003A6224(void *, f32);
void func_003A640C(void *, f32);
void func_003A6700(void *, f32);
void func_003A60C8(VehicleEntity_006B7328 *);
void func_003A0028(Motion *);
void func_003A02D8(Motion *, void *);
void func_0039E818(VehicleEntity_006B7328 *, f32);
void func_0039D31C(VehicleEntity_006B7328 *);
void func_0039E1A4(VehicleEntity_006B7328 *);
void func_003A0328(Motion *, f32);
void func_003A05D0(Motion *, f32);
void func_0039D168(VehicleEntity_006B7328 *);
void func_0020BD78(const Name &, s32, f32);
f32 func_003A5E1C(VehicleEntity_006B7328 *);
f32 func_003A5F8C(f32);
s32 EntityHandle_isValid(Target **);
void func_0039B130(Spark *, s128);
f32 func_004748AC(Vec, Vec);
void func_0039F964(VehicleEntity_006B7328 *);
void func_00168838(f32, f32);
void func_002782E0(Model *);
f32 func_003A6694(void *);
void func_002762BC(Model *, s32);
void func_00276240(Model *, s128, f32);
s32 func_003A668C(void *);
void func_003A58E4(Params *, const void *);
Target *getPlayer();
void VehicleEntity_006B7328_create(Params *);
void Entity_kill(VehicleEntity_006B7328 *);
void func_0027651C(Model *, s32);
void func_0039CD40(VehicleEntity_006B7328 *, s32);
s32 func_003A6A90(void *);
void func_00276308(Model *);
void func_00276258(Model *);
void func_002762A0(Model *);
f32 func_003A69F4(void *);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(func_004748AC(v, v)); }

static inline s128 colour(f32 r, f32 g, f32 b, f32 a)
{
    s128 rg = m2c_ee_ppacw_bits(g, r);
    s128 ba = m2c_ee_ppacw_bits(a, b);
    return m2c_ee_ppacw(ba, rg);
}

extern "C" void VehicleEntity_006B7328_update(VehicleEntity_006B7328 *self)
{
    func_003A6AF0(self);
    f32 dt = D_00635488;
    func_003A6224(self->shake, dt);
    func_003A640C(self->fade, dt);
    func_003A6700(self->blink, dt);
    func_003A60C8(self);
    func_003A0028(&self->motion);
    func_003A02D8(&self->motion, self->first);
    func_0039E818(self, dt);
    func_0039D31C(self);
    if (self->state < 4)
        func_0039E1A4(self);
    func_003A0328(&self->motion, dt);
    func_003A05D0(&self->motion, dt);
    func_0039D168(self);

    if (self->active) {
        if (self->countdown > 0 && --self->countdown == 0) {
            Name name = D_0071F260;
            func_0020BD78(name, 0, 1.0f);
        }
        self->motion.speed = func_003A5F8C(func_003A5E1C(self) * 150.1f);
        if (EntityHandle_isValid(&self->target)) {
            Target *target = self->target;
            Matrix m;
            if ((u8)target->vt->lookup(target, D_0071F280, &m)) {
                func_0039B130(self->spark, m.w);
                self->spark->distance =
                    length(__builtin_mips5900_vsub(15, target->position, self->motion.position, target->position)) * 10.0f;
            }
        }
        if (self->charge * 0.5f > 0.4f && !(self->frames % 30))
            func_0039F964(self);
        if (self->state == 7 && self->frames % 20 == 19)
            func_00168838(0.7f, 0.8f);
        f32 ratio = self->health / self->maximum;
        if (ratio < 0.7f) {
            if (self->parts[2].state != 1)
                self->parts[2].state = 1;
            if (ratio < 0.5f) {
                if (self->parts[3].state != 1)
                    self->parts[3].state = 1;
                if (ratio < 0.2f) {
                    if (self->parts[6].state != 1)
                        self->parts[6].state = 1;
                    if (self->parts[1].state != 1)
                        self->parts[1].state = 1;
                }
            }
        }
    }

    func_002782E0(self->model);
    if (!self->active) {
        if (self->health <= 0.0f) {
            if (self->state == 13) {
                self->fadePosition = (s128)self->motion.position;
                f32 amount = func_003A6694(self->fade);
                func_002762BC(self->model, 11);
                func_00276240(self->model, colour(0.5f, 0.5f, 0.5f, amount), 1.0f - amount);
                if (!func_003A668C(self->fade)) {
                    self->deadTime += D_00635488;
                    if (self->deadTime > 3.0f) {
                        Params params;
                        func_003A58E4(&params, self->params);
                        params.raised = true;
                        if (params.tracked) {
                            params.placed = true;
                            params.position = (s128)getPlayer()->position;
                        }
                        VehicleEntity_006B7328_create(&params);
                        Entity_kill(self);
                    } else {
                        func_0027651C(self->model, 0);
                        Model *model = self->model;
                        model->shaking = false;
                        model->active = false;
                    }
                }
            } else {
                func_0039CD40(self, 13);
            }
        } else if (self->state == 0) {
            if (!func_003A6A90(self->blink)) {
                func_0039CD40(self, 1);
                func_00276308(self->model);
                func_00276258(self->model);
                func_002762A0(self->model);
            } else {
                f32 amount = func_003A69F4(self->blink);
                func_002762BC(self->model, 11);
                func_00276240(self->model, colour(0.5f, 0.5f, 0.5f, amount), 1.0f - amount);
            }
        }
    }
    self->frames++;
}
