#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Vec {
    s128 q;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        s128 xy = m2c_ee_ppacw_bits(y, x);
        s128 zw = m2c_ee_ppacw_bits(w, z);
        q = m2c_ee_ppacw(zw, xy);
    }
};

/* Only the value at 0x20 is known. Its role is a guess from the constant. */
struct Camera {
    u8 pad[0x20];
    f32 blend;
};

extern "C" {
extern const Name D_006F99A0, D_006F99C0, D_006F99E0; /* "BossCamera" */
extern const Name D_006F9A10, D_006F9A30, D_006F9A50; /* "BossCamera" */
extern const char D_006F9990[];                       /* "mgm_c02" */
s32 mgsCamera_addView(Name, const Vec &, const Vec &, const Vec &, s32);
void mgsPlayer_setCollisionFilter(s32);
void mgsPlayer_takeWeapons();
void mgsCamera_ignoreObject(s32);
void MGSBossCamera_followPlayer(Camera *, s32);
void MGSBossCamera_followNear(Camera *, s32);
void MGSBossCamera_apply(Camera *, Name);
void mgsCamera_startView(Name, s32);
Name Octaword_fromText(const char *);
void mgsStage_setMusic(Name);
}

/* Starts the fight against the elephant: collision tests leave it out, a camera of its own follows the player, and the
 * boss music begins. */
extern "C" void mgsBoss_beginElephant(s32 id, Camera *camera)
{
    mgsPlayer_setCollisionFilter(id);
    mgsCamera_ignoreObject(id);
    mgsCamera_addView(D_006F99A0, Vec(0.0f, 0.0f, 0.0f, 0.0f), Vec(0.0f, 10.0f, 10.0f, 0.0f),
                  Vec(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
    camera->blend = 0.2f;
    MGSBossCamera_followPlayer(camera, 0);
    MGSBossCamera_apply(camera, D_006F99C0);
    mgsCamera_startView(D_006F99E0, 0);
    mgsStage_setMusic(Octaword_fromText(D_006F9990));
}

/* Starts the last fight, probably against the Ocelot monkey: a near camera follows the player, whose weapons are all
 * put away and blocked. */
extern "C" void mgsBoss_beginOcelot(s32 id, Camera *camera)
{
    mgsCamera_addView(D_006F9A10, Vec(0.0f, 0.0f, 0.0f, 0.0f), Vec(0.0f, 10.0f, 10.0f, 0.0f),
                  Vec(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
    camera->blend = 0.2f;
    MGSBossCamera_followNear(camera, 0);
    MGSBossCamera_apply(camera, D_006F9A30);
    mgsCamera_startView(D_006F9A50, 2);
    mgsPlayer_takeWeapons();
}
