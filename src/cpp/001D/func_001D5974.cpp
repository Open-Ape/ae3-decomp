#include "common.h"

struct Name { u128 a, b; };

struct Params {
    Name n[13];
    f32 collision_radius;
    f32 damage;
    f32 damage_radius;
    f32 life;
    f32 peak_height;
    f32 peak_time;
    f32 quake;
    f32 reflection;
    f32 scale;
    f32 sensor_radius;
    f32 shadow_radius;
};

extern "C" {
extern char D_006DA908[];
extern char D_006DA910[];
extern char D_006DA918[];
extern char D_006DA920[];
extern char D_006DA930[];
extern char D_006DA940[];
extern char D_006DA950[];
extern char D_006DA958[];
extern char D_006DA968[];
extern char D_006DA978[];
extern char D_006DA988[];
extern char D_006DA990[];
extern char D_006DA9A0[];
extern char D_006DA9A8[];
extern char D_006DA9B0[];
extern char D_006DA9B8[];
extern char D_006DA9D0[];
extern char D_006DA9D8[];
extern char D_006DA9E8[];
extern char D_006DA9F0[];
extern char D_006DAA00[];
extern char D_006DAA10[];
extern char D_006DAA18[];
extern char D_006DAA28[];
extern char D_006DAA30[];
extern char D_006DAA40[];
Name Octaword_fromText(const char *s) throw();
Name func_002BB3BC(void *x, const char *s, Name n) throw();
f32 func_002BB1D0(void *x, const char *s, f32 def) throw();
}

extern "C" void func_001D5974(void *self, Params *out, void *x)
{
    out->n[0] = func_002BB3BC(x, D_006DA918, Octaword_fromText(D_006DA908));
    out->n[1] = func_002BB3BC(x, D_006DA920, Octaword_fromText(D_006DA910));
    out->n[2] = func_002BB3BC(x, D_006DA930, Octaword_fromText(D_006DA910));
    out->n[3] = func_002BB3BC(x, D_006DA940, Octaword_fromText(D_006DA910));
    out->n[4] = func_002BB3BC(x, D_006DA950, Octaword_fromText(D_006DA910));
    out->n[5] = func_002BB3BC(x, D_006DA958, Octaword_fromText(D_006DA910));
    out->n[6] = func_002BB3BC(x, D_006DA968, Octaword_fromText(D_006DA910));
    out->n[7] = func_002BB3BC(x, D_006DA978, Octaword_fromText(D_006DA910));
    out->n[8] = func_002BB3BC(x, D_006DA988, Octaword_fromText(D_006DA910));
    out->n[9] = func_002BB3BC(x, D_006DA990, Octaword_fromText(D_006DA910));
    out->n[10] = func_002BB3BC(x, D_006DA9A0, Octaword_fromText(D_006DA910));
    out->n[11] = func_002BB3BC(x, D_006DA9A8, Octaword_fromText(D_006DA910));
    out->n[12] = func_002BB3BC(x, D_006DA9B0, Octaword_fromText(D_006DA910));
    out->collision_radius = func_002BB1D0(x, D_006DA9B8, 1.0f);
    out->damage = func_002BB1D0(x, D_006DA9D0, 1.0f);
    out->damage_radius = func_002BB1D0(x, D_006DA9D8, 1.0f);
    out->life = func_002BB1D0(x, D_006DA9E8, 1.0f);
    out->peak_height = func_002BB1D0(x, D_006DA9F0, 30.0f);
    out->peak_time = func_002BB1D0(x, D_006DAA00, 3.0f);
    out->quake = func_002BB1D0(x, D_006DAA10, 0.0f);
    out->reflection = func_002BB1D0(x, D_006DAA18, 5.0f);
    out->scale = func_002BB1D0(x, D_006DAA28, 1.0f);
    out->sensor_radius = func_002BB1D0(x, D_006DAA30, 1.0f);
    out->shadow_radius = func_002BB1D0(x, D_006DAA40, 1.0f);
}
