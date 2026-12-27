/*
 * A monkey is caught. While it is in the net it does nothing (HeldProcess). Then the player holds it up, it plays one of four
 * motions, grows long and thin and is gone (CapturedProcess, with the player's action "Getyou" at the same time).
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

using namespace simd;

/* The savegame, as far as it is used here. */
struct GameState {
    u8 pad00[0xCC];
    bool caught[1];             /* 0xCC: for each monkey by its number (column index of monkeyprofile.exdb) */
};
extern GameState playerStatus;

namespace monkey {

/* The net has the monkey: it does nothing. */
struct HeldProcess : Process {
    Body *body;                 /* 0x04 */

    HeldProcess(Body *body)
    {
        Model *model = body->model;
        this->body = body;
        Puppet_setContext(model, 13);
        Puppet_setRate(model, 0, 0.2f);      /* its motion goes on slowly */
    }
    virtual s32 onHit(Entity *, const Hit *) { return HIT_UNDECIDED; }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish) { return PROCESS_RUNS; }
};

/* The player holds the monkey up. It hangs at the point "getyou" that the player's action gives it in each frame. */
struct CapturedProcess : Process {
    Body *body;                 /* 0x04 */
    Matrix place;               /* 0x10: where it is at the start */
    u32 way;                    /* 0x50: which of the four motions of the player: 0 to 3 */
    f32 time;                   /* 0x54: seconds since the start */
    f32 angle;                  /* 0x58: at the start */

    CapturedProcess(Body *body, u32 way, const Matrix &place)
    {
        this->body = body;
        time = 0.0f;
        this->way = way;
        this->place = place;
    }
    virtual s32 onHit(Entity *, const Hit *) { return HIT_UNDECIDED; }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);
};

extern "C" {

Process *monkeyProcess_createHeld(Body *body)
{
    return new HeldProcess(body);
}

Process *monkeyProcess_createCaptured(Body *body, s32 way, const Matrix *place)
{
    return new CapturedProcess(body, way, *place);
}

}

static inline Vector transformPoint(const CapturedProcess *self, Vector p)
{
    Vector t, out;
    t = __builtin_mips5900_vmulbc(15, (Vector)self->place.row[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vector)self->place.row[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vector)self->place.row[2], p, 4, t);
    out = __builtin_mips5900_vmaddbc(15, t, (Vector)self->place.row[3], p, 8, out);
    return out;
}

/* The point (0, 0, 0) of the matrix. */
static inline Vector getOrigin(const CapturedProcess *self)
{
    /* matching device: the register of the second row settles those of all four. */
    s128 row0 = self->place.row[0];
    register s128 row1 asm("vf3") = self->place.row[1];
    s128 row2 = self->place.row[2];
    s128 row3 = self->place.row[3];
    Vector p = vf0;
    Vector t, out;
    t = __builtin_mips5900_vmulbc(15, (Vector)row0, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vector)row1, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vector)row2, p, 4, t);
    out = __builtin_mips5900_vmaddbc(15, t, (Vector)row3, p, 8, out);
    return out;
}

static inline void playMotion(Model *model, const Octaword *motion)
{
    if (Puppet_setMotion(model, motion, 0, 0, 0.0f))
        Puppet_applyMotions(model);
}

/*
 *   0.0 to 0.3 s  it shakes: grows wider and lower in turns
 *   0.3 to 0.9 s  it hangs still
 *   0.9 to 1.4 s  it becomes thin and up to nine times as high, turns round four times (ways 0 and 1) and fades to white
 *   1.4 s         it is gone; a gadget of the player that it carried flies away
 */
s32 CapturedProcess::update(StopWish)
{
    static const NameText GETYOU1 = {"ape_nrm_getyou_b"}, GETYOU2 = {"ape_nrm_getyou2_b"}, GETYOU3 = {"ape_nrm_getyou3_b"};
    static const NameText GETYOU4 = {"ape_nrm_getyou4_b"}, ROOT = {"jnt_root"};
    static const KeyText HOLD = {"getyou"};
    Body *body = this->body;
    Model *model = body->model;
    Octaword name;
    Matrix hold;
    Vector v;

    if (time == 0.0f) {
        s32 first = 1;
        model->unknown_A1 = first;
        v = getOrigin(this);
        Puppet_setPosition(model, &v);
        Vector forward;
        forward = __builtin_mips5900_vsub(11, vf0, vf0, forward);
        forward = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, forward);
        Puppet_setDirection(model, transformPoint(this, forward));
        model->unknown_AC = false;
        angle = Puppet_getAngle(model);
        if (way == first) {
            name = GETYOU2;
            playMotion(model, &name);
        } else if (way == 2) {
            name = GETYOU3;
            playMotion(model, &name);
        } else if (way == 3) {
            name = GETYOU4;
            playMotion(model, &name);
        } else {
            name = GETYOU1;
            playMotion(model, &name);
        }
        Puppet_getMotionLength(model, 0, 0);
        playerStatus.caught[body->profile->index] = true;
    } else {
        Matrix_construct(&hold);
        if (monkeyBody_getHold(body, HOLD, &hold)) {
            Puppet_setPosition(model, (Vector *)&hold.row[3]);
            hold.row[3] = (s128)vf0;
            name = ROOT;
            monkeyBody_turnJoint(body, name, &hold);
        }
    }

    f32 now = time + game_pictureTime;
    time = now;
    if (now < 0.3f) {
        f32 swing = fastSin(now * 5.23598719f) * 6.2831855f;
        f32 width = 1.25f - fastCos(swing) * 0.25f;
        f32 height = fastCos(swing) * 0.25f + 0.75f;
        *(u128 *)&model->scale = makeVector(width, height, width, 1.0f);
    } else if (now < 0.9f) {
        *(u128 *)&model->scale = makeVector(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (now < 1.4f) {
        f32 end = (now - 0.9f) * 3.49065828f;       /* 0 to a quarter of a circle in half a second */
        /* matching device: the register of the original. */
        register f32 c asm("$f0") = fastCos(end);
        c *= c;
        f32 width = c * 0.6f + 0.05f;
        c = fastCos(end);
        c *= c;
        f32 height = 9.0f - c * 8.3f;
        *(u128 *)&model->scale = makeVector(width, height, width, 1.0f);
        if (way < 2)
            Puppet_setAngle(model, angle + (1.0f - fastCos(end)) * 25.132742f);
        Puppet_setContext(model, 11);
        Puppet_setFog(model, makeVector(1.0f, 1.0f, 1.0f, 0.0f), end * end);
        monkeyBody_endLamp(body);
    } else {
        if (body->gadget)
            monkeyBody_throwGadget(body);
        return PROCESS_DONE;
    }
    return PROCESS_RUNS;
}

}
