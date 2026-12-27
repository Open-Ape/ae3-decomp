#include "game/entity/BusterEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -fforce-addr retains the effect handle across calls. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
typedef simd::Octaword Name;
struct Handle { u16 id, generation; };
struct Link { u8 pad[8]; s32 id; };
struct Track {
    s32 counters[3];
    s128 points[3];
    s32 values[6];
};
struct Params { f32 a, b, c; };
struct Descriptor { Name name; Params params; u8 pad[0x14]; };
struct Control { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Control *control; };

}

extern "C" {
extern BusterEntity *D_00697C34;
extern u32 gameRandom;
extern u8 BusterEntity_vtable[];
extern const char D_007130C8[], D_007130D8[], D_007130E0[], D_00712A68[];
void Octaword_fromText(Name *, const char *);
void Entity_construct_base(BusterEntity *, const char *, s32, Name *, s32);
void ModelNode_construct(BusterModel *);
void ModelNode_load(BusterModel *, const Name *, const Name *, s32);
void ModelNode_setShown(BusterModel *, u8);
f32 easeInOutEarly(f32);
void PointTween_startFrom(BusterVectorTrack *, s128, s128, f32 (*)(f32), f32);
s32 player_getCharacter();
s32 player_getCostume();
void playerFile_make(Name *, const char *, s32, s32, const char *);
void MotionPart_construct(Params *);
void MotionClip_construct(Descriptor *, const Name *, const Params *);
void *MotionPlayer_clearQueue(s32);
Node *MotionPlayer_queueMotion(void *, Descriptor *, s32, f32);
f32 Random_float(void *, f32, f32);
void *effects_playAlong(void *, s128 *, s128, s128, s128);
void *EffectHandle_playback(u16 *);

void BusterEntity_construct(BusterEntity *self, s32 owner, const Name *key, s128 pos, s128 dir,
                   const char *effect, f32 distance, f32 scale)
{
    Name name, formatted;
    Descriptor desc;
    Params params;
    Handle handle;
    Name particle;
    /* matching device: share the unit scale across the descriptor and effect. */
    f32 one = 1.0f;
    asm("" : "+r"(one));
    Octaword_fromText(&name, D_007130C8);
    Entity_construct_base(self, D_007130D8, 0x120, &name, 2);
    *(void **)self = BusterEntity_vtable;
    ModelNode_construct(&self->model);
    *(s32 *)&self->owner = owner;
    Track *track = (Track *)&self->path;
    track->points[0] = 0;
    D_00697C34 = self;
    track->points[1] = 0;
    track->points[2] = 0;
    self->direction = dir;
    self->distance = distance;
    track->counters[0] = 0;
    track->counters[1] = 0;
    track->counters[2] = 0;
    track->values[0] = 0;
    track->values[1] = 0;
    track->values[2] = 0;
    track->values[3] = 0;
    track->values[4] = 0;
    track->values[5] = 0;
    self->stopped = false;
    self->fading = false;
    self->found = false;
    self->countdown = 0;
    ModelNode_load(&self->model, key, key, 1);
    ModelNode_setShown(&self->model, 1);

    Vec delta = __builtin_mips5900_vmulf(15, (Vec)dir, distance, delta);
    Vec target = __builtin_mips5900_vadd(15, (Vec)pos, delta, delta);
    f32 step = distance * 0.0076923072f;
    self->time = step;
    self->duration = step;
    PointTween_startFrom(&self->path, pos, (s128)target, easeInOutEarly, step);
    s32 index = player_getCharacter();
    playerFile_make(&formatted, D_00712A68, index, player_getCostume(), D_007130E0);
    name = formatted;
    MotionPart_construct(&params);
    MotionClip_construct(&desc, &name, &params);
    void *group = MotionPlayer_clearQueue(((Link *)self->model.player)->id);
    MotionPlayer_queueMotion(group, &desc, 0, one)->control->enabled = 1;

    f32 radius = scale * Random_float(&gameRandom, 0.8f, 1.2f);
    Octaword_fromText(&particle, effect);
    /* matching device: keep the radius in an FPU register until the scale pack. */
    asm("" : "+f"(radius));
    s128 xy = m2c_ee_ppacw_bits(one, one);
    s128 zw = m2c_ee_ppacw_bits(0.0f, one);
    Vec unit = (Vec)m2c_ee_ppacw(zw, xy);
    Vec size = __builtin_mips5900_vmulf(15, unit, radius, size);
    effects_playAlong(&handle, (s128 *)&particle.lo, pos, (s128)size, dir);
    ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
}
}
