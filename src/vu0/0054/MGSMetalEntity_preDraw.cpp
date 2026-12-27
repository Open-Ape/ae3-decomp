#include "game/entity/MGSMetalEntity.h"
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
register v4sf vz asm("vf0");

/* matching device: use the VU accumulator for XYZ and clear W separately. */
static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v4sf z = vz;
    return __builtin_mips5900_vmulbc(8, z, z, 1, v);
}

static inline v4sf UnitY()
{
    /* matching device: reserve a VU destination. The two masks define XZW and Y
       before any component is read by the cross product. */
    v4sf v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

/* Inferred from the basis updates and model calls. */
struct Matrix { v4sf x, y, z, pos; };
extern "C" {
void Matrix_construct(Matrix *);
u128 simd_normalize(u128);
u128 simd_withW(u128, f32);
void MGSMetalBody_tiltMatrix(Matrix *, simd::Vector *);
s32 Model_replaceTextureNumber(void *, s32, s32);
void Model_setMatrix(void *, Matrix *);
void MGSMetalBody_turnDrillJoints(simd::Vector *);
void *Model_getShapes(void *);
void *Model_getCollision(void *);
s32 SensorSet_submit(void *, MGSMetalEntity *, s32, s32);
s32 ModelCollision_submit(void *, MGSMetalEntity *);
void boss_ColorFlash_apply(void *);
void Model_enableFog(void *, s32);

void MGSMetalEntity_preDraw(MGSMetalEntity *self)
{
    Matrix m;
    Matrix_construct(&m);
    simd::Vector *pos = &self->body.position;
    m.z = (v4sf)simd_normalize(self->body.direction);
    v4sf v = Cross(UnitY(), m.z);
    u128 x = simd_normalize((u128)v);
    /* matching device: reload the Z row into vf2 before transferring the new X row. */
    register v4sf z asm("vf2") = m.z;
    asm("" : "+r"(x) : "j"(z));

    m.x = (v4sf)x;
    m.y = Cross(z, (v4sf)x);
    m.pos = (v4sf)simd_withW((u128)*pos, 1.0f);
    self->position = *pos;
    MGSMetalBody_tiltMatrix(&m, pos);
    s32 texture = self->blender.texture;
    /* The slot table starts at 0x348 and is indexed in eight-byte steps. */
    Model_replaceTextureNumber(self->body.model, texture, *(s32 *)((u32)self + ((u32)self->blender.index << 3) + 0x348));
    Model_setMatrix(self->body.model, &m);
    MGSMetalBody_turnDrillJoints(pos);
    SensorSet_submit(Model_getShapes(self->body.model), self, -1, 0);
    ModelCollision_submit(Model_getCollision(self->body.model), self);
    boss_ColorFlash_apply(self->body.hitEffect);
    if (!self->body.hitEffectRuns)
        Model_enableFog(self->body.model, 0);
}
}
