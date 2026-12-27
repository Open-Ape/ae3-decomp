// PlayerSwimming_beginShootNet: enters the swimming state that throws the net: starts the two body clips and the camera clip, sets
// the two camera shake tracks and raises a splash in front of the actor. Field names are inferred from their use.
/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 y;
    u8 pad60[0x80];
    s128 facing;
    u8 padF0[0x70];
    f32 leanX, leanY;
    u8 pad168[8];
    f32 tiltX, tiltY, tiltZ;
    u8 pad17C[0x344 - 0x17C];
    f32 surface;
    u8 pad348[0x88];
    u8 sound[0x470];
    s32 motion;
};
struct Action;
typedef s32 (Action::*State)();
typedef f32 (*Ease)(f32);
/* matching device: the end values are const members set in a constructor. The compiler then knows that these stores cannot
   change the actor height read before them, which puts the height load after the last multiplication. */
struct Range {
    const f32 from, to;
    Range(f32 a, f32 b) : from(a), to(b) {}
};
struct Place {};
struct Track { f32 start, duration; Ease curve; f32 value; Range range; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    void *owner;
    State next;
    u8 pad38[6];
    bool still;
    u8 pad3F[0x78 - 0x3F];
    s32 splash;
    Track shake[2];
    s32 delay, frames;
    u8 padB4[4];
    s32 thrown;
};
struct Name { s128 key[2]; };
struct Playback { f32 frame, limit, speed; };
struct Clip { Name name; s128 params; };
struct CameraClip { Name name; Playback playback; u8 pad[0x14]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Parts { u8 pad[8]; void *root; };
struct Rig { u8 pad[4]; Parts *parts; };
struct Camera { u8 pad[4]; Rig *rig; };
struct Handle { u16 index, generation; };

/* matching device: pextlw replaces the Y lane in a general register. */
static inline s128 WithY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: pack the low pair before the high pair. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: retain the hardware minimum for constant times. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

inline void *operator new(unsigned int, void *p, Place) { return p; }

extern "C" {
extern Camera *D_00697220;
extern const State PlayerSwimming_Step_ShootNet;
extern const char D_0070F730[], D_0070F958[], D_0070F968[], D_0070F978[], D_0070F988[];
extern f32 game_pictureRate, game_pictureTime;
void PlayerBody_turnToRight(Actor *, f32);
s32 playerMotion_makeWhole(Clip *, const char *);
void *PlayerBody_getMotionPlayer(Actor *);
Node *MotionPlayer_queueMotion(void *, void *, s32, f32);
void PlayerBody_slowDown(Actor *, f32);
void gadget_getModelName(Name *, const char *);
void MotionPart_construct(Playback *);
void MotionClip_construct(CameraClip *, const Name *, const Playback *);
void *MotionPlayer_clearQueue(void *);
f32 easeOut(f32);
Name Octaword_fromText(const char *);
void effects_playScaled(Handle *, const Name *, s128, s128);
void PlayerEffects_playSoundAtBody(void *, const char *);
s32 PlayerState_updateAll(Action *);
}

extern "C" s32 PlayerSwimming_beginShootNet(Action *self)
{
    Actor *actor = self->actor;
    f32 zero = 0.0f;
    actor->motion = 0x1F;
    actor->tiltX = zero;
    actor->tiltZ = zero;
    actor->tiltY = zero;
    actor->leanY = zero;
    actor->leanX = zero;
    PlayerBody_turnToRight(actor, 15.707961f);
    self->still = true;
    Clip net, body;
    playerMotion_makeWhole(&net, D_0070F958);
    playerMotion_makeWhole(&body, D_0070F730);
    Node *node = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &net, 8, 1.0f);
    node->part->enabled = 1;
    node = MotionPlayer_queueMotion(node, &body, 5, 0.25f);
    node->part->enabled = 1;
    self->delay = (s32)(game_pictureRate * 0.2f);
    self->frames = (s32)(game_pictureRate * 0.28f);
    self->thrown = 1;
    PlayerBody_slowDown(actor, zero);

    Camera *camera = D_00697220;
    Name shot, found;
    gadget_getModelName(&found, D_0070F968);
    shot = found;
    CameraClip clip;
    Playback playback;
    MotionPart_construct(&playback);
    MotionClip_construct(&clip, &shot, &playback);
    MotionPlayer_queueMotion(MotionPlayer_clearQueue(camera->rig->parts->root), &clip, 0, 1.0f)->part->enabled = 1;

    Vec ahead = __builtin_mips5900_vmulf(15, (Vec)actor->facing, 15.0f, (Vec)actor->facing);
    self->shake[0].start = zero;
    self->shake[0].value = zero;
    f32 time0 = game_pictureTime * 10.0f;
    self->shake[0].curve = easeOut;
    self->shake[1].value = zero;
    self->shake[0].start = smaller(zero, time0);
    f32 time1 = game_pictureTime * 25.0f;
    s128 position = actor->position;
    self->shake[1].start = zero;
    self->shake[1].start = smaller(zero, time1);
    self->shake[0].duration = time0;
    self->shake[1].duration = time1;
    f32 rate = game_pictureRate;
    f32 frames = rate * 50.499996f;
    f32 wait = frames * 0.016666666f;
    self->splash = (s32)wait;
    f32 height = actor->y;
    Vec point = (Vec)WithY(position, height);
    new (&self->shake[0].range, Place()) Range(zero, 1.0f);
    self->shake[1].curve = easeOut;
    point = __builtin_mips5900_vadd(15, point, ahead, point);
    new (&self->shake[1].range, Place()) Range(zero, 1.0f);
    s128 surface = WithY((s128)point, actor->surface);
    Handle handle;
    Name name = Octaword_fromText(D_0070F978);
    effects_playScaled(&handle, &name, surface, Pack(1.0f, 1.0f, 1.0f, 0.0f));
    PlayerEffects_playSoundAtBody(actor->sound, D_0070F988);
    self->next = PlayerSwimming_Step_ShootNet;
    return PlayerState_updateAll(self);
}
