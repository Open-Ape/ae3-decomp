/* Sets up the boss scene lights: two ambient and two directional ones, with colours from the parameter table. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
struct Scene;

/* Light entries as they are copied into the per-kind lists of the scene. Layouts and names are inferred. */
struct Light {
    const u8 *vt;
    Name name;
    u128 color;
    bool enabled;
    s32 mask;
    Light(const Name &n, u128 c) : name(n), color(c), enabled(false), mask(15) {}
};

extern "C" {
extern const u8 Scene_Ambient_vtable[], Scene_DirLight_vtable[];
extern const char D_006BCD00[], D_006BCD08[], D_006BCD10[], D_006BCD18[];
f32 func_0010B0D4(s32, s32);
void func_002810C4(Scene *);
void *func_00281870();
Scene *func_00281994(void *);
s32 func_0027D194(Scene *, const Light &);
s32 func_0027D2FC(Scene *, const Light &);
Name Octaword_fromText(const char *);
}

struct AmbientLight : Light {
    AmbientLight(const Name &n, u128 c) : Light(n, c) { vt = Scene_Ambient_vtable; }
};

struct DirectionalLight : Light {
    u128 direction;
    DirectionalLight(const Name &n, u128 c, u128 d) : Light(n, c)
    {
        vt = Scene_DirLight_vtable;
        direction = d;
    }
};

static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 color(s32 row)
{
    f32 r = func_0010B0D4(row, 0);
    f32 g = func_0010B0D4(row, 1);
    f32 b = func_0010B0D4(row, 2);
    f32 a = func_0010B0D4(row, 3);
    return makeVec(r, g, b, a);
}

extern "C" void func_00112270()
{
    u128 ambient0 = color(0);
    u128 direct0 = color(1);
    u128 ambient1 = color(2);
    u128 direct1 = color(3);
    Scene *scene = func_00281994(func_00281870());

    AmbientLight first(Octaword_fromText(D_006BCD00), ambient0);
    AmbientLight second(Octaword_fromText(D_006BCD08), ambient1);
    first.mask = 16;
    second.mask = 16;
    func_0027D2FC(scene, first);
    func_0027D2FC(scene, second);

    u128 forward = makeVec(0.0f, 0.0f, 1.0f, 0.0f);
    DirectionalLight third(Octaword_fromText(D_006BCD10), direct0, forward);
    DirectionalLight fourth(Octaword_fromText(D_006BCD18), direct1, forward);
    third.mask = 16;
    fourth.mask = 16;
    func_0027D194(scene, third);
    func_0027D194(scene, fourth);
    func_002810C4(scene);
}
