#include "common.h"

struct Name { u128 a, b; };

struct Param {
    Name name;
    Name animation;
    Name eff_hit;
    Name eff_launch;
    Name eff_mark;
    Name eff_miss;
    Name eff_trail;
    Name model;
    Name se_hit;
    Name se_launch;
    Name se_mark;
    Name se_trail;
    f32 collision_radius;
    f32 cycle;
    f32 dist;
    f32 life;
    f32 scale;
    f32 velocity;
    s32 releasePoint;
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills the settings of one paralyzer from the file: model, motion, effects, sounds, radius, cycle, distance, life,
 * speed and release point, with defaults for missing values. */
extern "C" void ExdbParalyzerParam_readRow(void *self, Param *out, void *x)
{
    out->name = exdb_getName(x, "name", Octaword_fromText("noname"));
    out->animation = exdb_getName(x, "animation", Octaword_fromText(""));
    out->eff_hit = exdb_getName(x, "eff_hit", Octaword_fromText(""));
    out->eff_launch = exdb_getName(x, "eff_launch", Octaword_fromText(""));
    out->eff_mark = exdb_getName(x, "eff_mark", Octaword_fromText(""));
    out->eff_miss = exdb_getName(x, "eff_miss", Octaword_fromText(""));
    out->eff_trail = exdb_getName(x, "eff_trail", Octaword_fromText(""));
    out->model = exdb_getName(x, "model", Octaword_fromText("ape_weapon_heart_b"));
    out->se_hit = exdb_getName(x, "se_hit", Octaword_fromText(""));
    out->se_launch = exdb_getName(x, "se_launch", Octaword_fromText(""));
    out->se_mark = exdb_getName(x, "se_mark", Octaword_fromText(""));
    out->se_trail = exdb_getName(x, "se_trail", Octaword_fromText(""));
    out->collision_radius = exdb_getFloat(x, "collision_radius", 4.0f);
    out->cycle = exdb_getFloat(x, "cycle", 0.5f);
    out->dist = exdb_getFloat(x, "dist", 20.0f);
    out->life = exdb_getFloat(x, "life", 4.0f);
    out->scale = exdb_getFloat(x, "scale", 1.0f);
    out->velocity = exdb_getFloat(x, "velocity", 2.0f);
    out->releasePoint = exdb_getInt(x, "releasePoint", 0x20);
}
