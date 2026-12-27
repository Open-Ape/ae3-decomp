/*
 * The lights of a scene without a stage: white light from everywhere and from two sides. Menus use it, and a new scene has it
 * until the lights of the stage are loaded.
 *
 * matching device: the lights have types of their own here, because the order of the instructions only comes out right when
 * the pointer to the virtual functions is an ordinary field.
 */

#include "game/types.h"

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
extern const u8 Scene_Light_vtable[], Scene_Ambient_vtable[], Scene_DirLight_vtable[];
extern const Name LIGHT_NAME_ambient, LIGHT_NAME_sun1, LIGHT_NAME_sun2;     /* "ambient", "sun1", "sun2" */
void Scene_clearLights(Scene *self);
}

/* Scene::Light, Scene::Ambient and Scene::DirLight of game/models/scene.h. */
struct Light {
    const u8 *vtable;
    Name name;
    u128 color;
    bool off;
    s32 mask;

    Light(const Name &name, u128 color) : name(name), color(color), off(false), mask(15) { vtable = Scene_Light_vtable; }
    ~Light() { vtable = Scene_Light_vtable; }
};

struct Ambient : Light {
    Ambient(const Name &name, u128 color) : Light(name, color) { vtable = Scene_Ambient_vtable; }
};

struct DirLight : Light {
    u128 direction;

    DirLight(const Name &name, u128 direction, u128 color) : Light(name, color), direction(direction)
    {
        vtable = Scene_DirLight_vtable;
    }
};

extern "C" {
s32 Scene_addAmbient(Scene *self, const Light &light);
s32 Scene_addDirLight(Scene *self, const Light &light);
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: packs floats that are in integer registers; there is no builtin for that. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Removes all lights of the scene and adds "ambient", "sun1" and "sun2". The suns stand high on opposite sides. */
extern "C" void Scene_addDefaultLights(Scene *self)
{
    Scene_clearLights(self);
    Scene_addAmbient(self, Ambient(Name(LIGHT_NAME_ambient), vec4(0.6f, 0.6f, 0.6f, 1.0f)));
    Scene_addDirLight(self, DirLight(Name(LIGHT_NAME_sun1), vec4(-1.0f, 1.0f, -1.0f, 0.0f), vec4(0.7f, 0.7f, 0.7f, 0.0f)));
    Scene_addDirLight(self, DirLight(Name(LIGHT_NAME_sun2), vec4(1.0f, 1.0f, 1.0f, 0.0f), vec4(0.7f, 0.7f, 0.7f, 0.0f)));
}
