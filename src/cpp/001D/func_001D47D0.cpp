#include "common.h"

struct Name { u128 a, b; };

struct Params {
    Name model;
    Name names[12];
    f32 collision_radius;
    f32 damage;
    f32 life;
    f32 scale;
    f32 sensor_radius;
    f32 shadow_radius;
    f32 velocity;
    f32 yow;
    s32 pierce;
};

extern "C" {
extern char D_006DA6C8[];
extern char D_006DA6D0[];
extern char D_006DA6D8[];
extern char D_006DA6E0[];
extern char D_006DA6F0[];
extern char D_006DA700[];
extern char D_006DA708[];
extern char D_006DA718[];
extern char D_006DA728[];
extern char D_006DA738[];
extern char D_006DA748[];
extern char D_006DA750[];
extern char D_006DA758[];
extern char D_006DA768[];
extern char D_006DA770[];
extern char D_006DA780[];
extern char D_006DA798[];
extern char D_006DA7A0[];
extern char D_006DA7A8[];
extern char D_006DA7B0[];
extern char D_006DA7C0[];
extern char D_006DA7D0[];
extern char D_006DA7E0[];
extern char D_006DA7E8[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
s32 func_002BB2B0(void *x, const char *s, s32 def) throw();
}

extern "C" void func_001D47D0(void *self, Params *out, void *x)
{
    out->model = func_002BB3BC(x, D_006DA6D8, Octaword_fromText(D_006DA6C8));
    out->names[0] = func_002BB3BC(x, D_006DA6E0, Octaword_fromText(D_006DA6D0));
    out->names[1] = func_002BB3BC(x, D_006DA6F0, Octaword_fromText(D_006DA6D0));
    out->names[2] = func_002BB3BC(x, D_006DA700, Octaword_fromText(D_006DA6D0));
    out->names[3] = func_002BB3BC(x, D_006DA708, Octaword_fromText(D_006DA6D0));
    out->names[4] = func_002BB3BC(x, D_006DA718, Octaword_fromText(D_006DA6D0));
    out->names[5] = func_002BB3BC(x, D_006DA728, Octaword_fromText(D_006DA6D0));
    out->names[6] = func_002BB3BC(x, D_006DA738, Octaword_fromText(D_006DA6D0));
    out->names[7] = func_002BB3BC(x, D_006DA748, Octaword_fromText(D_006DA6D0));
    out->names[8] = func_002BB3BC(x, D_006DA750, Octaword_fromText(D_006DA6D0));
    out->names[9] = func_002BB3BC(x, D_006DA758, Octaword_fromText(D_006DA6D0));
    out->names[10] = func_002BB3BC(x, D_006DA768, Octaword_fromText(D_006DA6D0));
    out->names[11] = func_002BB3BC(x, D_006DA770, Octaword_fromText(D_006DA6D0));
    out->collision_radius = func_002BB1D0(x, D_006DA780, 1.0f);
    out->damage = func_002BB1D0(x, D_006DA798, 1.0f);
    out->life = func_002BB1D0(x, D_006DA7A0, 20.0f);
    out->scale = func_002BB1D0(x, D_006DA7A8, 1.0f);
    out->sensor_radius = func_002BB1D0(x, D_006DA7B0, 1.0f);
    out->shadow_radius = func_002BB1D0(x, D_006DA7C0, 1.0f);
    out->velocity = func_002BB1D0(x, D_006DA7D0, 1.0f);
    out->yow = func_002BB1D0(x, D_006DA7E0, 0.0f);
    out->pierce = func_002BB2B0(x, D_006DA7E8, 0);
}
