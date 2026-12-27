#include "game/entity/MGSMetalEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

typedef void (*Update)(MGSMetalBody *);

extern "C" {
extern f32 game_pictureTime;
extern const Update MGSMetalStateHandlers[];
extern simd::Octaword D_006FB4B0;
void MGSMetalBody_lookAtPlayer(MGSMetalBody *);
void MGSMetalBody_glideCamera(MGSMetalBody *, const simd::Octaword *);
void MGSMetalBody_updateCorners(MGSMetalBody *);
void MGSMetalBody_updateEyeLight(MGSMetalBody *, void *);
void MGSMetalBody_updateGuns(MGSMetalBody *);
void MGSMetalBody_updateCannons(MGSMetalBody *);
void MGSMetalBody_updateMissiles(MGSMetalBody *);
void MGSMetalBody_turnDrills(MGSMetalBody *);
void boss_ColorFlash_update(void *);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec blend(Vec a, Vec b, f32 t)
{
    Vec x = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
    Vec y = __builtin_mips5900_vmulf(15, b, t, b);
    return __builtin_mips5900_vadd(15, x, y, x);
}

extern "C" void MGSMetalEntity_update(MGSMetalEntity *self)
{
    MGSMetalBody *body = &self->body;
    if (self->body.flash > 0.0f)
        self->body.flash -= game_pictureTime;
    if (self->body.stun > 0.0f)
        self->body.stun -= game_pictureTime;
    self->body.options = 0;
    MGSMetalBody_lookAtPlayer(body);
    s32 stage = 3 - (self->body.health - 1) / 330;
    self->body.stage = stage;
    if (stage >= 4)
        self->body.stage = 3;
    else if (stage < 0)
        self->body.stage = 0;
    MGSMetalStateHandlers[self->body.mode](body);
    Vec point = blend(body->start, body->end, (body->progress + body->progressOffset) * 0.01f);
    body->position = (Vec)setW((s128)point, 1.0f);
    simd::Octaword name = D_006FB4B0;
    MGSMetalBody_glideCamera(body, &name);
    MGSMetalBody_updateCorners(body);
    MGSMetalBody_updateEyeLight(body, &self->blender);
    MGSMetalBody_updateGuns(body);
    MGSMetalBody_updateCannons(body);
    MGSMetalBody_updateMissiles(body);
    MGSMetalBody_turnDrills(body);
    boss_ColorFlash_update(body->hitEffect);
}
