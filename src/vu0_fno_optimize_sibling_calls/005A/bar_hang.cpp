/* States of an actor hanging from a bar: approach, attach, hang and release. The motion names start with "hgr_s_". */
#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

namespace {
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0x10];
    Track position;
    u8 pad70[0xD0 - 0x70];
    u128 swing;
    u128 facing;
    u8 padF0[0x200 - 0xF0];
    Track velocity;
    u8 pad260[0x2E8 - 0x260];
    u8 effect[0x3D0 - 0x2E8];
    u8 sound[0x478 - 0x3D0];
    u8 visible;
    u8 pad479[0x48C - 0x479];
    s32 flags;
    u8 pad490[0x834 - 0x490];
    f32 blend;
    u8 pad838[0x840 - 0x838];
    s32 mode;
    u8 pad844[0x8B8 - 0x844];
    s32 held;
    u8 pad8BC[0x900 - 0x8BC];
    u128 target;
    u8 aimed;
};

struct Hang;
typedef s32 (Hang::*Handler)();

struct Hang {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    BarPart *bar;
    s32 turn;
    u8 pad3C;
    bool settled;
    u8 pad3E[2];
    s32 hold, delay;
    u8 pad48[4];
    s32 frames;
};

struct Release {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0x38 - 0x24];
    f32 elapsed;
};

struct Pose { u128 row[4]; };
struct Name { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
}

extern "C" {
void PlayerFace_setMood(void *, s32);
void PlayerBody_land(Actor *);
s32 PlayerStand_create(Actor *, s32);
s32 PlayerJump_create(Actor *, s32, f32, f32);
s32 PlayerBody_wantsToPush(Actor *);
f32 playerClimb_angleOfXZ(f32, f32);
s32 PlayerBody_hasInput(Actor *, s32);
void PlayerBody_hideGadget(Actor *);
void PlayerBody_closeGadgetSelect(Actor *);
void *PlayerBody_getMotionPlayer(Actor *);
s32 PlayerBody_isMotionOver(Actor *);
void PlayerBody_setUntouchable(Actor *, f32);
u128 PlayerBody_getLeftDirection(Actor *);
void PlayerBody_startSlide(Actor *, f32);
void PlayerEffects_playGrab(void *, s32);
void PlayerEffects_raiseDust(void *, s32);
void PlayerEffects_say(void *, s32);
s32 player_getCostume();
s32 playerMotion_makeWhole(Name *, const char *);
s32 PlayerState_updateAll(Hang *);
Node *MotionPlayer_queueMotion(void *, Name *, s32, f32);
void Heading_set(u128 *, u128);
void Heading_turnTo(u128 *, u128, f32);
f32 Random_nextFloat(void *);
s32 PlayerGrip_getPlayerMatrix(BarPart *, Pose *);
void Matrix_construct(Pose *);
f32 simd_getX(u128);
f32 simd_getY(u128);
f32 simd_getZ(u128);
u128 Vector_withHeight(u128, f32);
s32 BarPart_getIfInReach(BarPart *);
s32 PlayerHangerState_followHanger(Hang *, bool);
void PlayerHangerState_updateSide(Hang *, Pose *);

extern f32 game_pictureRate, game_pictureTime;
extern Entity *currentPlayer;
extern u8 gameRandom[];
extern const u128 D_00710DB0; /* "bar_interface" */
extern const Handler PlayerHangerState_Step_BeginHang, PlayerClimb_Step_BeginHold;
extern const char D_00710E50[], D_00710E68[], D_00710E78[], D_00710EE0[];
}

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 GetY(u128 v)
{
    f32 y;
    /* matching device: read the low word after rotating Y into it. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Vertical(f32 y) { return (u128)m2c_ee_vec4_bits(0.0f, y, 0.0f, 0.0f); }
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline u128 Cross(u128 a, u128 b)
{
    return (u128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline u128 Normalize(u128 v)
{
    /* The squared length and the result share one variable. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (u128)r;
}

/* Stops a track at a point: the horizontal part and the height have a track each. */
#define DEFINE_SET(NAME, FIELD)                                        \
    static inline void NAME(Actor *actor, u128 v)                      \
    {                                                                  \
        u128 flat = Vector_withHeight(v, 0.0f);                            \
        actor->FIELD.path.value = flat;                                \
        actor->FIELD.path.end = flat;                                  \
        actor->FIELD.path.start = flat;                                \
        actor->FIELD.path.time = actor->FIELD.path.duration = 0.0f;    \
        f32 y = simd_getY(v);                                      \
        actor->FIELD.height.value = y;                                 \
        actor->FIELD.height.end = y;                                   \
        actor->FIELD.height.start = y;                                 \
        actor->FIELD.height.time = actor->FIELD.height.duration = 0.0f; \
    }
DEFINE_SET(SetPosition, position)
DEFINE_SET(SetVelocity, velocity)

static inline s32 LetGo(Hang *self)
{
    Actor *actor = self->actor;
    f32 rate = 1.0f;
    actor->blend = rate;
    PlayerEffects_playGrab(actor->sound, 7);
    return PlayerJump_create(actor, 2, rate, 0.0f);
}

static inline bool Within(s32 frames, f32 count)
{
    return frames < (s32)(game_pictureRate * count * 0.016666666f);
}

extern "C" {

/* Follow the bar, or let go when it is lost or the release input arrives. */
s32 PlayerHangerState_followHanger(Hang *self, bool turning)
{
    Actor *actor = self->actor;
    f32 drop = player_getCostume() == 7 ? -5.5f : -2.5f;
    actor->swing = Vertical(drop);

    Pose grip;
    Matrix_construct(&grip);
    if (self->bar && PlayerGrip_getPlayerMatrix(self->bar, &grip)) {
        if (turning)
            PlayerHangerState_updateSide(self, &grip);
        SetPosition(actor, Add(grip.row[3], Vertical(-3.0f)));
        Heading_set(&actor->facing, grip.row[2]);
    } else if (actor->mode != 0x1A) {
        return LetGo(self);
    }
    if (PlayerBody_hasInput(actor, 8))
        return LetGo(self);
    return 0;
}

/* Select the standing, left or right motion from the side the input points to. */
void PlayerHangerState_updateSide(Hang *self, Pose *grip)
{
    Actor *actor = self->actor;
    f32 side = GetY(Cross(PlayerBody_getLeftDirection(actor), grip->row[2]));
    s32 turn;
    if (PlayerBody_hasInput(actor, 2))
        turn = side < 0.0f ? 1 : 2;
    else
        turn = 0;
    const char *const motions[3] = {D_00710E50, D_00710E68, D_00710E78};
    const f32 rates[3] = {1.0f, 2.0f, 2.0f};
    self->bar->side = side;
    if (self->turn != turn) {
        self->turn = turn;
        Name name;
        playerMotion_makeWhole(&name, motions[turn]);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &name, 5, rates[turn]);
    }
}

/* While hanging after a hit, starts the final recovery motion after 1.5 seconds or as early as half a second with
 * stick input. */
/* Recover from a hit while hanging. */
s32 PlayerHangerState_recoverFromHit(Hang *self)
{
    Actor *actor = self->actor;
    /* The height track is cleared from the duration just stored. */
    actor->velocity.path.value = 0;
    actor->velocity.path.end = 0;
    actor->velocity.path.start = 0;
    actor->velocity.path.duration = 0.0f;
    actor->velocity.path.time = 0.0f;
    actor->velocity.height.value = actor->velocity.path.duration;
    actor->velocity.height.end = actor->velocity.path.duration;
    actor->velocity.height.start = actor->velocity.path.duration;
    actor->velocity.height.duration = actor->velocity.path.duration;
    actor->velocity.height.time = actor->velocity.path.duration;
    if (--self->delay == 0)
        PlayerBody_setUntouchable(actor, 1.0f);
    s32 moving = PlayerBody_hasInput(actor, 2);
    if (!moving)
        self->settled = true;
    if (self->hold > 0) {
        if (--self->hold == 0 || (Within(self->hold, 60.499996f) && moving)) {
            actor->flags &= ~0x100;
            Name name;
            playerMotion_makeWhole(&name, D_00710EE0);
            MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &name, 3, 2.0f)->part->enabled = 1;
            self->hold = 0;
        }
    } else if (PlayerBody_isMotionOver(actor)) {
        self->next = PlayerHangerState_Step_BeginHang;
        return PlayerState_updateAll(self);
    }
    return PlayerHangerState_followHanger(self, false);
}

/* Take hold of the bar and turn it towards the actor. */
s32 PlayerClimb_begin(Hang *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x5820;
    PlayerFace_setMood(actor->effect, 0);
    actor->held = 1;
    PlayerBody_closeGadgetSelect(actor);
    PlayerBody_hideGadget(actor);
#ifdef VERSION_SCPS_15096
    PlayerBody_land(actor);
#else
    bool visible = actor->visible;
    PlayerBody_land(actor);
    if (visible)
        actor->visible = 1;
#endif
    self->bar = (BarPart *)currentPlayer->query(D_00710DB0);
    self->turn = BarPart_getIfInReach(self->bar);

    BarPart *bar = self->bar;
    u128 position = WithY(WithY(actor->position.path.value, actor->position.height.value), 0.0f);
    u128 offset = Sub(position, Vector_withHeight(bar->position, 0.0f));
    f32 z = simd_getZ(offset);
    bar->yaw = -playerClimb_angleOfXZ(simd_getX(offset), z);
    bar->held = true;
    PlayerEffects_say(actor->sound, 2);
    self->frames = 3;
    self->next = PlayerClimb_Step_BeginHold;
    return PlayerState_updateAll(self);
}

/* Fly from the bar to the target. */
s32 PlayerPush_push(Release *self)
{
    Actor *actor = self->actor;
    self->elapsed += game_pictureTime;
    u128 offset = Sub(actor->target, WithY(actor->position.path.value, actor->position.height.value));
    u128 direction = Normalize(WithY(offset, 0.0f));
    Heading_turnTo(&actor->facing, direction, 20.943947f);
    SetVelocity(actor, Scale(direction, 10.0f));
    if (Random_nextFloat(gameRandom) < 0.1f)
        PlayerEffects_raiseDust(actor->sound, 0);
    if (self->elapsed > 1.1f && (!PlayerBody_wantsToPush(actor) || PlayerBody_hasInput(actor, 8))) {
        actor->aimed = 0;
        PlayerBody_startSlide(actor, 0.0f);
        return PlayerStand_create(actor, 8);
    }
    return 0;
}
}
