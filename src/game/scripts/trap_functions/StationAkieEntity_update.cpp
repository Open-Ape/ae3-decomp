/* Akie in each frame: her face, her next motion, and her head follows the player. It stands beside trap_functions.cpp because
 * its vectors need registers of their own. */
#include "game/scripts/travel_station.h"
#include "game/models/puppet.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));
/* matching device: x, y and z of this register are always 0, w is 1. */
register Floats unit asm("vf0");

struct Matrix {
    s128 rows[4];
};

/* A motion of the character, as it lies in the memory. */
struct Motion {
    virtual void virtual_00();
    virtual void release();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual f32 length();
};

extern "C" {
Entity *getPlayer();
Entity *rcCar_getCar();                    /* the vehicle of the player, or 0 */
s32 SoundStream_isAnyPlaying(u8 channel);              /* a voice is heard */
void I3dMotionHandle_construct(Motion **out, s32 motion);
Matrix *Puppet_getMatrix(Puppet *puppet);
void Puppet_applyMotions(Puppet *puppet);
s32 Puppet_setMotion(Puppet *puppet, const simd::Octaword *motion, u8 force, u32 layer, f32 time);
f32 Puppet_getMotionLength(Puppet *puppet, s32 motion, s32 layer);
void Puppet_update(Puppet *puppet);
Matrix *Animator_getModelMtxArray(void *animator);      /* the matrices of the bones in the space of the model */
void Matrix_construct(Matrix *matrix);
void Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
extern f32 game_pictureTime;                      /* seconds of a field */
extern s32 D_006499AC;
}

/* matching device: the forward vector and its squared length have separate registers. */
static inline Floats unitForward(Floats v)
{
    register Floats t asm("vf2") = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    asm("" : "+j"(t));
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, t, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline Floats unitDelta(Floats level, Floats goal)
{
    Floats t = __builtin_mips5900_vmul(15, level, level, level);
    /* matching device: the goal keeps its register until here. */
    asm("" : "+j"(t) : "j"(level), "j"(goal));
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, t, 1));
    return __builtin_mips5900_vmulf(15, level, q, level);
}

/* The vector without its height. */
static inline Floats levelOf(s128 v)
{
    s128 low;
    /* matching device: puts the zero between x and z without a conversion. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"(v));
    return (Floats)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline f32 clamp(f32 x, f32 low, f32 high)
{
    /* matching device: the compiler does not use these instructions. */
    asm("max.s %0,%1,%2" : "=f"(x) : "f"(x), "f"(low));
    asm("min.s %0,%1,%2" : "=f"(x) : "f"(x), "f"(high));
    return x;
}

extern "C" void StationAkieEntity_turnHead(StationAkieEntity *self);

extern "C" void StationAkieEntity_update(StationAkieEntity *self)
{
    struct {
        Motion *motion;
        Matrix body;
        Matrix head;
    } local;

    Puppet_update(self->puppet);
    s32 playing = self->puppet->layers[0].playing.motion;
    if (SoundStream_isAnyPlaying(1) != 0) {
        f32 time = self->talkTime + game_pictureTime;
        self->talkTime = time;
        if (time > 1.2f || time < 0.6f)
            self->talkTime = 0.6f;
    } else {
        self->talkTime = 0.0f;
    }
    npcFace_setForMotion(0, self->puppet, 1);
    npcFace_setByName(0, self->puppet, "npc_aki_cdemo_station", 2, self->talkTime);

    /* the next motion begins at the end of this one */
    I3dMotionHandle_construct(&local.motion, playing);
    f32 played = self->puppet->layers[0].playing.time;
    Motion *motion = local.motion;
    if (motion->length() <= played) {
        Puppet *puppet = self->puppet;
        if (Puppet_setMotion(puppet, &self->nextMotion, 0, 0, 0.0f) != 0)
            Puppet_applyMotions(puppet);
        Puppet_getMotionLength(puppet, 0, 0);
        self->puppet->layers[0].loops = true;
    }

    /* matching device: the other way stands at the end of the function. */
    if (__builtin_expect(!self->still, 1)) {
        const Matrix *body = Puppet_getMatrix(self->puppet);
        local.body.rows[0] = body->rows[0];
        local.body.rows[1] = body->rows[1];
        local.body.rows[2] = body->rows[2];
        local.body.rows[3] = body->rows[3];
        void *animator = Puppet_getAnimator(self->puppet);
        s128 target = *(s128 *)&getPlayer()->position;
        Entity *vehicle = rcCar_getCar();
        if (vehicle && D_006499AC == 3)
            target = *(s128 *)&vehicle->position;
        StationAkieEntity_turnHead(self);
        const Matrix *bone = Animator_getModelMtxArray(animator) + self->head;
        Matrix_construct(&local.head);
        Matrix_multiply(&local.head, &local.body, bone);

        /* matching device: which register has which vector, and when each one is loaded. */
        register Floats axis asm("vf1") = levelOf(local.head.rows[2]);
        register Floats forward asm("vf2") = unitForward(axis);
        asm("" : "+j"(forward) : : "memory");
        register Floats goal asm("vf3") = (Floats)target;
        asm("" : "+j"(goal) : "j"(forward) : "memory");
        register Floats origin asm("vf1") = *(Floats *)&local.body.rows[3];
        asm("" : "+j"(origin));
        Floats delta = __builtin_mips5900_vsub(15, goal, origin, goal);
        register Floats toPlayer asm("vf1") = unitDelta(levelOf((s128)delta), goal);
        Floats cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(forward, toPlayer), toPlayer, forward);
        f32 side;
        /* matching device: takes y out of the vector. */
        asm("sll %0,%1,0" : "=r"(side) : "r"(m2c_ee_prot3w((s128)cross)));
        if (side > 0.02f)
            self->turn += clamp((side - 0.02f) * 0.5f, 0, 0.02f);
        else if (side < -0.02f)
            self->turn += clamp((side + 0.02f) * 0.5f, -0.02f, 0);
        self->turn = clamp(self->turn, -0.5235986114f, 0.5235986114f);      /* 30 degrees */
    } else {
        self->turn = 0.0f;
    }
    motion = local.motion;
    if (motion != 0)
        motion->release();
}
