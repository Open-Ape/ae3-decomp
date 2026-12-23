// func_005A29A4: enters the swimming state that throws the net: starts the two body clips and the camera clip, sets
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
extern const State D_0070F950;
extern const char D_0070F730[], D_0070F958[], D_0070F968[], D_0070F978[], D_0070F988[];
extern f32 D_00635484, D_00635488;
void func_0034528C(Actor *, f32);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, void *, s32, f32);
void func_00345570(Actor *, f32);
void func_003327B0(Name *, const char *);
void func_0031AD24(Playback *);
void func_0031AE68(CameraClip *, const Name *, const Playback *);
void *func_0031B15C(void *);
f32 func_0057F64C(f32);
Name Octaword_fromText(const char *);
void func_00165518(Handle *, const Name *, s128, s128);
void func_00349B50(void *, const char *);
s32 func_00351218(Action *);
}

extern "C" s32 func_005A29A4(Action *self)
{
    Actor *actor = self->actor;
    f32 zero = 0.0f;
    actor->motion = 0x1F;
    actor->tiltX = zero;
    actor->tiltZ = zero;
    actor->tiltY = zero;
    actor->leanY = zero;
    actor->leanX = zero;
    func_0034528C(actor, 15.707961f);
    self->still = true;
    Clip net, body;
    func_00350FA8(&net, D_0070F958);
    func_00350FA8(&body, D_0070F730);
    Node *node = func_0031AF8C(func_00344DA0(actor), &net, 8, 1.0f);
    node->part->enabled = 1;
    node = func_0031AF8C(node, &body, 5, 0.25f);
    node->part->enabled = 1;
    self->delay = (s32)(D_00635484 * 0.2f);
    self->frames = (s32)(D_00635484 * 0.28f);
    self->thrown = 1;
    func_00345570(actor, zero);

    Camera *camera = D_00697220;
    Name shot, found;
    func_003327B0(&found, D_0070F968);
    shot = found;
    CameraClip clip;
    Playback playback;
    func_0031AD24(&playback);
    func_0031AE68(&clip, &shot, &playback);
    func_0031AF8C(func_0031B15C(camera->rig->parts->root), &clip, 0, 1.0f)->part->enabled = 1;

    Vec ahead = __builtin_mips5900_vmulf(15, (Vec)actor->facing, 15.0f, (Vec)actor->facing);
    self->shake[0].start = zero;
    self->shake[0].value = zero;
    f32 time0 = D_00635488 * 10.0f;
    self->shake[0].curve = func_0057F64C;
    self->shake[1].value = zero;
    self->shake[0].start = smaller(zero, time0);
    f32 time1 = D_00635488 * 25.0f;
    s128 position = actor->position;
    self->shake[1].start = zero;
    self->shake[1].start = smaller(zero, time1);
    self->shake[0].duration = time0;
    self->shake[1].duration = time1;
    f32 rate = D_00635484;
    f32 frames = rate * 50.499996f;
    f32 wait = frames * 0.016666666f;
    self->splash = (s32)wait;
    f32 height = actor->y;
    Vec point = (Vec)WithY(position, height);
    new (&self->shake[0].range, Place()) Range(zero, 1.0f);
    self->shake[1].curve = func_0057F64C;
    point = __builtin_mips5900_vadd(15, point, ahead, point);
    new (&self->shake[1].range, Place()) Range(zero, 1.0f);
    s128 surface = WithY((s128)point, actor->surface);
    Handle handle;
    Name name = Octaword_fromText(D_0070F978);
    func_00165518(&handle, &name, surface, Pack(1.0f, 1.0f, 1.0f, 0.0f));
    func_00349B50(actor->sound, D_0070F988);
    self->next = D_0070F950;
    return func_00351218(self);
}
