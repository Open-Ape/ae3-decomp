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
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Fills the settings of one grenade from the file: model, effects, sounds, the mark on the model where the fuse burns,
 * damage, life time, arc, bounce and sizes, with defaults. */
extern "C" void ExdbGrenadeParam_readRow(void *self, Params *out, void *x)
{
    out->n[0] = exdb_getName(x, D_006DA918, Octaword_fromText(D_006DA908));
    out->n[1] = exdb_getName(x, D_006DA920, Octaword_fromText(D_006DA910));
    out->n[2] = exdb_getName(x, D_006DA930, Octaword_fromText(D_006DA910));
    out->n[3] = exdb_getName(x, D_006DA940, Octaword_fromText(D_006DA910));
    out->n[4] = exdb_getName(x, D_006DA950, Octaword_fromText(D_006DA910));
    out->n[5] = exdb_getName(x, D_006DA958, Octaword_fromText(D_006DA910));
    out->n[6] = exdb_getName(x, D_006DA968, Octaword_fromText(D_006DA910));
    out->n[7] = exdb_getName(x, D_006DA978, Octaword_fromText(D_006DA910));
    out->n[8] = exdb_getName(x, D_006DA988, Octaword_fromText(D_006DA910));
    out->n[9] = exdb_getName(x, D_006DA990, Octaword_fromText(D_006DA910));
    out->n[10] = exdb_getName(x, D_006DA9A0, Octaword_fromText(D_006DA910));
    out->n[11] = exdb_getName(x, D_006DA9A8, Octaword_fromText(D_006DA910));
    out->n[12] = exdb_getName(x, D_006DA9B0, Octaword_fromText(D_006DA910));
    out->collision_radius = exdb_getFloat(x, D_006DA9B8, 1.0f);
    out->damage = exdb_getFloat(x, D_006DA9D0, 1.0f);
    out->damage_radius = exdb_getFloat(x, D_006DA9D8, 1.0f);
    out->life = exdb_getFloat(x, D_006DA9E8, 1.0f);
    out->peak_height = exdb_getFloat(x, D_006DA9F0, 30.0f);
    out->peak_time = exdb_getFloat(x, D_006DAA00, 3.0f);
    out->quake = exdb_getFloat(x, D_006DAA10, 0.0f);
    out->reflection = exdb_getFloat(x, D_006DAA18, 5.0f);
    out->scale = exdb_getFloat(x, D_006DAA28, 1.0f);
    out->sensor_radius = exdb_getFloat(x, D_006DAA30, 1.0f);
    out->shadow_radius = exdb_getFloat(x, D_006DAA40, 1.0f);
}
