/* matching device: -mvu0-use-vf1-vf31 for the vector builtins. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Matrix { s128 x, y, z, w; };
struct Volume { s128 pos, rot, size; };
struct Pose { u8 pad[0x30]; Vec position; s128 target; };
struct Part {
    u8 pad0[0x110];
    Vec position;
    u8 pad120[0x60];
    Vec target;
    u8 pad190[0x60];
    Volume body;
    u8 pad220[0x40];
    Volume head;
    u8 pad290[0x50];
};
struct Owner {
    u8 pad0[0x120];
    bool moving;
    u8 pad121[0x1F];
    Part parts[4];
    u8 padCC0[0xF40 - 0xCC0];
    Volume volume;
    u8 padF70[0x20];
    Vec position;
    u8 padFA0[0x60];
    Pose *pose;
    u8 pad1004[0xC];
    Vec target;
    u8 pad1020[0x10E8 - 0x1020];
    s32 timer;
};
struct WaitingForGetOut {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x28];
    s32 count, index;
    u8 pad48[8];
    Vec origin;
    Vec position, target;
    bool hold;
};
struct Player { u8 pad[0x30]; Vec position; };

extern "C" {
Player *getPlayer();
u8 EntitySwitches_isSensorOn(s32 *);
bool RangeCameraEntity_isPlayerNotRiding(Owner *);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void collision_addBox(s32, s128, const Matrix *, s128, Owner *, s32);
}

static inline Vec MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)m2c_ee_ppacw(zw, xy);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Matrix rotation(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

static inline void place(WaitingForGetOut *self, Owner *owner, const Vec &position, const Vec &target, m2c_ee_v4si d)
{
    Vec offset = (Vec)d;
    Vec at = add(position, offset);
    Pose *pose = owner->pose;
    self->position = at;
    self->target = add(target, offset);
    pose->position = at;
    pose->target = (s128)self->target;
}

extern "C" void WaitingForGetOut_onPreDraw(WaitingForGetOut *self)
{
    /* matching device: declared first to take the first stack slot. */
    Matrix body;
    self->count++;
    /* matching device: the offset is held as an integer vector to select its register. */
    m2c_ee_v4si d = (m2c_ee_v4si)sub(getPlayer()->position, self->origin);
    Owner *owner = self->owner;
    if (!owner->moving)
        d = (m2c_ee_v4si)MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    if (self->index == -1) {
        place(self, owner, owner->position, owner->target, d);
    } else if (!self->hold) {
        Part *part = &owner->parts[self->index];
        place(self, owner, part->position, part->target, d);
    }
    if (EntitySwitches_isSensorOn(&self->owner->timer) && RangeCameraEntity_isPlayerNotRiding(self->owner)) {
        Matrix m;
        s128 q = self->owner->volume.rot;
        Matrix_construct(&m);
        body = *Matrix_fromQuaternion(&m, q);
        Owner *owner = self->owner;
        /* matching device: the size is read before the other arguments. */
        s128 size = owner->volume.size;
        collision_addBox(1, owner->volume.pos, &body, size, owner, 99);
    }
    if (self->index != -1) {
        Part *part = &self->owner->parts[self->index];
        Volume *volumes[2] = { &part->body, &part->head };
        if (RangeCameraEntity_isPlayerNotRiding(self->owner) && EntitySwitches_isSensorOn(&self->owner->timer)) {
            for (s32 i = 0; i < 2; i++) {
                Owner *owner = self->owner;
                Matrix m = rotation(volumes[i]->rot);
                collision_addBox(1, volumes[i]->pos, &m, volumes[i]->size, owner, i + 0x50);
            }
        }
    }
}
