/* The two functions of boss_LightCtrl that go through all lights.
 * matching device: they need -fforce-addr (build.flags of this folder), otherwise they would stand in pink.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/pink_local.h"

/* The names of the lights in the scene, bright and dark ones in turn; only the point light has no bright partner. */
struct LightNames {
    const char *name[9];
};

static inline void construct(boss_StageLight *lights)
{
    for (s32 left = 15; left != -1; --left)
        boss_StageLight_construct(lights++);
}

static inline void constructBase(boss_LightCtrl *self, const char *text, u128 origin)
{
    TextName name(text);
    boss_bossBase_construct_base(self, asName(name), origin, ENTITY_BOSS);
}

extern "C" {

/* Looks up the nine lights of the scene and keeps their colors; at first the bright ones shine. */
void boss_LightCtrl_construct(boss_LightCtrl *self)
{
    constructBase(self, "LightCtrl", vectorZwFirst(0.0f, 0.0f, 0.0f, 0.0f));
    *(const void ***)self = boss_LightCtrl_vtable;
    construct(self->lights);
    LightNames names = {{"ambientLight_bright1", "ambientLight_dark1", "amb0", "amb1", "directionalLight_bright1",
                         "directionalLight_dark1", "dir0", "dir1", "pointLight_dark1"}};
    void *scenes = getSceneManager();
    Octaword name;
    octawordFromText(&name, "default");
    void *scene = SceneManager_find(scenes, &name);
    self->count = 9.0f;
    WorldMatrix unused;
    Scene_getLightIds(scene, &unused);
    for (s32 i = 0; i < self->count; ++i) {
        octawordFromText(&name, names.name[i]);
        self->lights[i].light = Scene_findLightId(scene, &name);
        (u128 &)self->lights[i].color = Scene_getLightColor(scene, self->lights[i].light);
        (u128 &)self->lights[i].secondColor = Scene_getLightOtherColor(scene, self->lights[i].light);
    }
    self->lights[0].group = 0;
    self->lights[1].group = 1;
    self->lights[2].group = 0;
    self->lights[3].group = 1;
    self->lights[4].group = 0;
    self->lights[5].group = 1;
    self->lights[6].group = 0;
    self->lights[7].group = 1;
    /* pointLight_dark1 is in the group of the bright lights; the seven lights behind it are not used, and their
     * groups are no groups at all: the list in the original source was probably too short */
    self->lights[8].group = 0;
    self->lights[9].group = 0;
    self->lights[10].group = 0;
    self->lights[11].group = 0x02C63E21;
    self->lights[12].group = 0xFFE86E14;
    self->lights[13].group = 0x00455FF1;
    self->lights[14].group = 0x0CDCDCDC;
    self->lights[15].group = -1;
    self->brightness[0] = 1.0f;
    self->brightness[1] = 0.0f;
}

}

/* A vector whose fourth float is read with a function and written with another. */
struct Color;
struct ColorLane {
    Color *const color;
    const s32 axis;
    ColorLane(Color *color, s32 axis) : color(color), axis(axis) {}
    operator f32() const;
    void operator=(f32 value) const;
    void operator=(const ColorLane &other) const { *this = (f32)other; }
};
struct Color {
    s128 q;
    ColorLane operator[](s32 axis) const { return ColorLane((Color *)this, axis); }
};
/* matching device: reads the color as a vector, as the product does */
inline ColorLane::operator f32() const { return simd_Vector_get((u128)(s128)*(const Vec *)&color->q, axis); }
inline void ColorLane::operator=(f32 value) const { color->q = (s128)simd_Vector_with((u128)color->q, axis, value); }

/* A color times the brightness; the fourth float stays. */
static inline void dim(Color &out, const Color &in, f32 brightness)
{
    out.q = (s128)__builtin_mips5900_vmulf(15, (Vec)in.q, brightness, (Vec)in.q);
    out[3] = in[3];
}

/* Gives each light its color times the brightness of its group; a light with brightness 0 is switched off. */
extern "C" void boss_LightCtrl_apply(boss_LightCtrl *self)
{
    void *scenes = getSceneManager();
    void *scene = SceneManager_find(scenes, addressOf(Octaword_fromText("default")));
    Color color;
    for (s32 i = 0; (f32)i < self->count; ++i) {
        const boss_StageLight &light = self->lights[i];
        if (self->brightness[light.group] == 0.0f)
            Scene_setLightOff(scene, light.light, true);
        else
            Scene_setLightOff(scene, light.light, false);
        dim(color, (const Color &)light.color, self->brightness[light.group]);
        Scene_setLightColor(scene, light.light, (u128)color.q);
        dim(color, (const Color &)light.secondColor, self->brightness[light.group]);
        Scene_setLightOtherColor(scene, light.light, (u128)color.q);
    }
}
