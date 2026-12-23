/* Gives a scene its default lights: one ambient light and two directional ones. Names are inferred. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

struct Name {
    u128 half[2];
    Name(const Name &other)
    {
        half[0] = other.half[0];
        half[1] = other.half[1];
    }
};

struct Scene;

extern "C" {
extern const u8 Scene_Ambient_vtable[], Scene_DirLight_vtable[], D_006A4508[];
extern const Name D_006ED990, D_006ED9B0, D_006ED9D0; /* "ambient", "sun1", "sun2" */
void func_0027D5E4(Scene *);
}

struct Light {
    const u8 *vt;
    Name name;
    u128 color;
    bool enabled;
    s32 mask;
    Light(const Name &n, u128 c) : name(n), color(c), enabled(false), mask(15) { vt = D_006A4508; }
    ~Light() { vt = D_006A4508; }
};

struct AmbientLight : Light {
    AmbientLight(const Name &n, u128 c) : Light(n, c) { vt = Scene_Ambient_vtable; }
};

struct DirectionalLight : Light {
    u128 direction;
    DirectionalLight(const Name &n, u128 d, u128 c) : Light(n, c), direction(d) { vt = Scene_DirLight_vtable; }
};

extern "C" {
s32 func_0027D2FC(Scene *, const Light &);
s32 func_0027D194(Scene *, const Light &);
}

static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" void func_0027CE10(Scene *scene)
{
    func_0027D5E4(scene);
    func_0027D2FC(scene, AmbientLight(Name(D_006ED990), makeVec(0.6f, 0.6f, 0.6f, 1.0f)));
    func_0027D194(scene, DirectionalLight(Name(D_006ED9B0), makeVec(-1.0f, 1.0f, -1.0f, 0.0f),
                                          makeVec(0.7f, 0.7f, 0.7f, 0.0f)));
    func_0027D194(scene, DirectionalLight(Name(D_006ED9D0), makeVec(1.0f, 1.0f, 1.0f, 0.0f),
                                          makeVec(0.7f, 0.7f, 0.7f, 0.0f)));
}
