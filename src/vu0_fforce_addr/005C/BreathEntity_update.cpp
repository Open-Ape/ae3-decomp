/* matching device: -mvu0-use-vf1-vf31 enables the vector sums and -fforce-addr keeps the three pose addresses. */
#include "game/entity/BreathEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Pose { s128 pos; s128 rotation, scale; u8 pad30[0x40]; };
struct Item {
    virtual void slot0() = 0;
    virtual s32 update(void *) = 0;
    u8 pad4[0xC], body[4];
};
/* The one-byte wrapper keeps the flag in a byte register, as in retail. */
struct Flag { bool on; };

extern "C" {
extern const Name D_00716750, D_00716770, D_00716790, D_007167B0;
extern const char D_007167D0[], D_007167D8[], D_007167E0[];
extern f32 game_pictureTime;
void Timer_advance(f32 *, f32);
void BreathEntity_updateBlowing(BreathEntity *);
void EntityOwnedEffectList_update(void *);
void playSoundIfNamed(const Name &);
Matrix PathMotion_update(void *, const Matrix *);
Matrix *PathMotion_getStep(void *);
Matrix *PathMotion_getMatrix(void *);
void PathMotion_setGivenFraction(void *, f32);
Vec *PathMotion_getPosition(void *);
/* matching device: the definition takes a quadword and a variable argument list. A vector argument keeps the sums in vf2 and vf3. */
void drawDebugTextAt(Vec, const char *);
void EntityTransform_drawBox(Pose *, s128, s32);
s32 isDebugDisplayOn();
void EntityTransform_construct(Pose *);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs without a float conversion. */
    s128 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

extern "C" void BreathEntity_update(BreathEntity *self)
{
    ++self->frames;
    Timer_advance(&self->time, 1.0f);
    BreathEntity_updateBlowing(self);
    if (self->callback)
        ((Item *)self->callback)->update(((Item *)self->callback)->body);
    EntityOwnedEffectList_update(self->states);

    Flag now = (Flag &)self->touching;
    if (now.on != ((Flag &)self->wasTouching).on && now.on == 1)
        self->touchBegins = 1;
    else
        self->touchBegins = 0;
    (Flag &)self->wasTouching = now;
    if (now.on && !(self->frames & 3)) {
        Name first = D_00716750;
        playSoundIfNamed(first);
        Name second = D_00716770;
        playSoundIfNamed(second);
        Name third = D_00716790;
        playSoundIfNamed(third);
    }
    if (self->touchBegins) {
        Name name = D_007167B0;
        playSoundIfNamed(name);
    }
    void *model = self->motion;
    ((Flag &)self->touching).on = 0;
    PathMotion_update(model, (Matrix *)self->modelMatrix);
    (Matrix &)self->motionMatrix[0] = *PathMotion_getStep(model);
    (Matrix &)self->modelMatrix[0] = *PathMotion_getMatrix(model);
    switch (self->direction) {
    case 0:
        if (self->moves)
            self->motionTime += game_pictureTime * self->settings.rate;
        if (self->motionTime > 1.0f) {
            self->motionTime = 1.0f;
            self->direction = 1;
        }
        break;
    case 1:
        if (self->moves)
            self->motionTime -= game_pictureTime * self->settings.rate;
        if (self->motionTime < 0.0f) {
            self->motionTime = 0.0f;
            self->direction = 0;
        }
        break;
    }
    PathMotion_setGivenFraction(model, self->motionTime);
    Vec origin = *PathMotion_getPosition(model);
    Vec point = __builtin_mips5900_vadd(15, origin, self->toMiddle, origin);
    Vec end = __builtin_mips5900_vadd(15, point, self->toEnd, point);
    ((Pose &)self->start).pos = (s128)origin;
    ((Pose &)self->middle).pos = (s128)point;
    ((Pose &)self->end).pos = (s128)end;
    drawDebugTextAt(origin, D_007167D0);
    s128 color = vec4(1.0f, 1.0f, 0.0f, 1.0f);
    EntityTransform_drawBox((Pose *)&self->start, color, 0);
    drawDebugTextAt((Vec)((Pose &)self->start).pos, D_007167D8);
    EntityTransform_drawBox((Pose *)&self->middle, color, 0);
    drawDebugTextAt((Vec)((Pose &)self->start).pos, D_007167E0);
    EntityTransform_drawBox((Pose *)&self->end, color, 0);
    if (isDebugDisplayOn()) {
        Pose pose;
        EntityTransform_construct(&pose);
        pose.pos = (s128)*PathMotion_getPosition(model);
        pose.scale = vec4(50.0f, 50.0f, 50.0f, 1.0f);
        EntityTransform_drawBox(&pose, color, 0);
    }
}
