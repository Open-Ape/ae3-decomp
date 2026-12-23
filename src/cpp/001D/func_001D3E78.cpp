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
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001D3E78(void *self, Param *out, void *x)
{
    out->name = func_002BB3BC(x, "name", Octaword_fromText("noname"));
    out->animation = func_002BB3BC(x, "animation", Octaword_fromText(""));
    out->eff_hit = func_002BB3BC(x, "eff_hit", Octaword_fromText(""));
    out->eff_launch = func_002BB3BC(x, "eff_launch", Octaword_fromText(""));
    out->eff_mark = func_002BB3BC(x, "eff_mark", Octaword_fromText(""));
    out->eff_miss = func_002BB3BC(x, "eff_miss", Octaword_fromText(""));
    out->eff_trail = func_002BB3BC(x, "eff_trail", Octaword_fromText(""));
    out->model = func_002BB3BC(x, "model", Octaword_fromText("ape_weapon_heart_b"));
    out->se_hit = func_002BB3BC(x, "se_hit", Octaword_fromText(""));
    out->se_launch = func_002BB3BC(x, "se_launch", Octaword_fromText(""));
    out->se_mark = func_002BB3BC(x, "se_mark", Octaword_fromText(""));
    out->se_trail = func_002BB3BC(x, "se_trail", Octaword_fromText(""));
    out->collision_radius = func_002BB1D0(x, "collision_radius", 4.0f);
    out->cycle = func_002BB1D0(x, "cycle", 0.5f);
    out->dist = func_002BB1D0(x, "dist", 20.0f);
    out->life = func_002BB1D0(x, "life", 4.0f);
    out->scale = func_002BB1D0(x, "scale", 1.0f);
    out->velocity = func_002BB1D0(x, "velocity", 2.0f);
    out->releasePoint = func_002BB2B0(x, "releasePoint", 0x20);
}
