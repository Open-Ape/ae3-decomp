#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern char D_006DAA88[];
extern char D_006DAA90[];
extern char D_006DAA98[];
extern char D_006DAAA0[];
extern char D_006DAAB0[];
extern char D_006DAAC0[];
extern char D_006DAAC8[];
extern char D_006DAAD8[];
extern char D_006DAAE8[];
extern char D_006DAAF8[];
extern char D_006DAB00[];
extern char D_006DAB08[];
extern char D_006DAB18[];
extern char D_006DAB20[];
extern char D_006DAB30[];
extern char D_006DAB48[];
extern char D_006DAB50[];
extern char D_006DAB60[];
extern char D_006DAB70[];
extern char D_006DAB80[];
extern char D_006DAB90[];
extern char D_006DABA0[];
extern char D_006DABB0[];
extern char D_006DABB8[];
extern char D_006DABC8[];
extern char D_006DABD8[];
extern char D_006DABE8[];
extern char D_006DABF8[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

struct Params {
    Name name;
    Name animation;
    Name damage_attrib;
    Name eff_hit;
    Name eff_launch;
    Name eff_miss;
    Name eff_trail;
    Name model;
    Name se_hit;
    Name se_launch;
    Name se_miss;
    Name se_trail;
    f32 collision_radius;
    f32 damage;
    f32 guide_close;
    f32 guide_vel;
    f32 guide_voffs;
    f32 launch_random;
    f32 life_max;
    f32 life_min;
    f32 scale;
    f32 sensor_radius;
    f32 shadow_radius;
    f32 vector_accel;
    f32 velocity_max;
    f32 velocity_min;
};

/* Reads one line of w_missile.exdb: effects, sounds, damage, life time, guidance and speed limits; missing or empty
 * values get a default. */
extern "C" void ExdbMissileParam_readRow(void *self, Params *out, void *x)
{
    out->name = exdb_getName(x, D_006DAA98, Octaword_fromText(D_006DAA88));
    out->animation = exdb_getName(x, D_006DAAA0, Octaword_fromText(D_006DAA90));
    out->damage_attrib = exdb_getName(x, D_006DAAB0, Octaword_fromText(D_006DAA90));
    out->eff_hit = exdb_getName(x, D_006DAAC0, Octaword_fromText(D_006DAA90));
    out->eff_launch = exdb_getName(x, D_006DAAC8, Octaword_fromText(D_006DAA90));
    out->eff_miss = exdb_getName(x, D_006DAAD8, Octaword_fromText(D_006DAA90));
    out->eff_trail = exdb_getName(x, D_006DAAE8, Octaword_fromText(D_006DAA90));
    out->model = exdb_getName(x, D_006DAAF8, Octaword_fromText(D_006DAA90));
    out->se_hit = exdb_getName(x, D_006DAB00, Octaword_fromText(D_006DAA90));
    out->se_launch = exdb_getName(x, D_006DAB08, Octaword_fromText(D_006DAA90));
    out->se_miss = exdb_getName(x, D_006DAB18, Octaword_fromText(D_006DAA90));
    out->se_trail = exdb_getName(x, D_006DAB20, Octaword_fromText(D_006DAA90));
    out->collision_radius = exdb_getFloat(x, D_006DAB30, 1.0f);
    out->damage = exdb_getFloat(x, D_006DAB48, 1.0f);
    out->guide_close = exdb_getFloat(x, D_006DAB50, 40.0f);
    out->guide_vel = exdb_getFloat(x, D_006DAB60, 60.0f);
    out->guide_voffs = exdb_getFloat(x, D_006DAB70, 20.0f);
    out->launch_random = exdb_getFloat(x, D_006DAB80, 60.0f);
    out->life_max = exdb_getFloat(x, D_006DAB90, 20.0f);
    out->life_min = exdb_getFloat(x, D_006DABA0, 10.0f);
    out->scale = exdb_getFloat(x, D_006DABB0, 1.0f);
    out->sensor_radius = exdb_getFloat(x, D_006DABB8, 1.0f);
    out->shadow_radius = exdb_getFloat(x, D_006DABC8, 1.0f);
    out->vector_accel = exdb_getFloat(x, D_006DABD8, 1.0f);
    out->velocity_max = exdb_getFloat(x, D_006DABE8, 60.0f);
    out->velocity_min = exdb_getFloat(x, D_006DABF8, 30.0f);
}
