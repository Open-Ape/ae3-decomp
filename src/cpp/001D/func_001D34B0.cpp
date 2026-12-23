#include "common.h"

struct Name { u128 a, b; };

struct WeaponParam {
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
    f32 VelHMax;
    f32 VelHMin;
    f32 VelHYaw;
    f32 VelVMax;
    f32 VelVMin;
    f32 collision_radius;
    f32 gravity;
    f32 life;
    f32 scale;
    f32 shadow_radius;
};

extern "C" {
extern char D_006DA408[];
extern char D_006DA410[];
extern char D_006DA418[];
extern char D_006DA420[];
extern char D_006DA430[];
extern char D_006DA438[];
extern char D_006DA448[];
extern char D_006DA458[];
extern char D_006DA468[];
extern char D_006DA478[];
extern char D_006DA490[];
extern char D_006DA498[];
extern char D_006DA4A0[];
extern char D_006DA4B0[];
extern char D_006DA4B8[];
extern char D_006DA4C8[];
extern char D_006DA4D0[];
extern char D_006DA4D8[];
extern char D_006DA4E0[];
extern char D_006DA4E8[];
extern char D_006DA4F0[];
extern char D_006DA508[];
extern char D_006DA510[];
extern char D_006DA518[];
extern char D_006DA520[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001D34B0(void *self, WeaponParam *out, void *x)
{
    out->name = func_002BB3BC(x, D_006DA418, Octaword_fromText(D_006DA408));
    out->animation = func_002BB3BC(x, D_006DA420, Octaword_fromText(D_006DA410));
    out->eff_hit = func_002BB3BC(x, D_006DA430, Octaword_fromText(D_006DA410));
    out->eff_launch = func_002BB3BC(x, D_006DA438, Octaword_fromText(D_006DA410));
    out->eff_mark = func_002BB3BC(x, D_006DA448, Octaword_fromText(D_006DA410));
    out->eff_miss = func_002BB3BC(x, D_006DA458, Octaword_fromText(D_006DA410));
    out->eff_trail = func_002BB3BC(x, D_006DA468, Octaword_fromText(D_006DA410));
    out->model = func_002BB3BC(x, D_006DA490, Octaword_fromText(D_006DA478));
    out->se_hit = func_002BB3BC(x, D_006DA498, Octaword_fromText(D_006DA410));
    out->se_launch = func_002BB3BC(x, D_006DA4A0, Octaword_fromText(D_006DA410));
    out->se_mark = func_002BB3BC(x, D_006DA4B0, Octaword_fromText(D_006DA410));
    out->se_trail = func_002BB3BC(x, D_006DA4B8, Octaword_fromText(D_006DA410));
    out->VelHMax = func_002BB1D0(x, D_006DA4C8, 20.0f);
    out->VelHMin = func_002BB1D0(x, D_006DA4D0, 10.0f);
    out->VelHYaw = func_002BB1D0(x, D_006DA4D8, 0.5f);
    out->VelVMax = func_002BB1D0(x, D_006DA4E0, 20.0f);
    out->VelVMin = func_002BB1D0(x, D_006DA4E8, 10.0f);
    out->collision_radius = func_002BB1D0(x, D_006DA4F0, 4.0f);
    out->gravity = func_002BB1D0(x, D_006DA508, 98.0f);
    out->life = func_002BB1D0(x, D_006DA510, 3.0f);
    out->scale = func_002BB1D0(x, D_006DA518, 1.0f);
    out->shadow_radius = func_002BB1D0(x, D_006DA520, 4.0f);
}
