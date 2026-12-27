#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
struct Handle { s32 word[4]; };

struct Item;
struct Source;
struct SourceTable {
    void *pad[6];
    f32 (*duration)(Source *);
};
struct Source { SourceTable *vt; };

/* Layout shared with the other handlers of this object. Field roles are inferred. */
struct Self {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x5C - 0x40];
    f32 counter;
    u8 pad60[0x154 - 0x60];
    Source **source;
    f32 height;
    f32 speed;
    u8 pad160[0x170 - 0x160];
    s128 origin;
    u8 pad180[0x1E8 - 0x180];
    bool active;
    u8 pad1E9[0x27C - 0x1E9];
    Item *item;
    void *context;
    s32 life;
};

extern "C" {
extern const char D_00715C20[], D_00715D70[], D_00715D88[], D_00715D98[], D_00715DB0[], D_00715DC8[], D_00715DD0[];
extern const Name D_00715D50;
Handle *effects_playAt(Handle *, const Name *, s128);
s32 EffectHandle_isAlive(Handle *);
void *EffectHandle_placement(Handle *);
void cameras_shake(f32, f32, f32, f32);
void vibration_play(s32, const Name &, f32, f32);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
s32 DamageRecord_getDamage(Item *);
void DamageRecord_destruct(Item *);
Vec getPlayerPosition(void);
f32 luaParam_getNumber(const char *, f32);
Name luaParam_getName(const char *, const char *);
void luaParam_setNamespace(const char *);
f32 Vector_dot(Vec, Vec);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline bool Finished(Self *self, f32 time)
{
    if (time < 0.0f || (*self->source)->vt->duration(*self->source) < time)
        return true;
    return false;
}

/* Counts a stored hit and returns 1 when the barrel is broken or its path has ended, then with effect, sound, camera
 * shake and vibration. */
extern "C" s32 BarrelEntity_checkDisappear(Self *self)
{
    luaParam_setNamespace(D_00715C20);
    if (self->active && self->item) {
        self->life -= DamageRecord_getDamage(self->item);
        Item *item = self->item;
        if (item) {
            DamageRecord_destruct(item);
            ::operator delete(item);
        }
        self->item = 0;
        self->speed = luaParam_getNumber(D_00715D70, 0.1f);
    }
    bool finished = Finished(self, self->counter);
    bool dead = self->life < 1;
    if (finished || dead) {
        Name effect = luaParam_getName(D_00715D98, D_00715D88);
        Name key = Octaword_fromText((const char *)&effect);
        Handle handle;
        effects_playAt(&handle, &key, self->origin);
        {
            Name sound = luaParam_getName(D_00715DB0, D_00715DC8);
            sound_playAt(sound, self->origin, 64, 64, 0, 0, 0, 1.0f);
        }
        if (EffectHandle_isAlive(&handle)) {
            f32 scale = luaParam_getNumber(D_00715DD0, 1.0f);
            *(s128 *)((u8 *)EffectHandle_placement(&handle) + 0x40) = MakeVec4(scale, scale, scale, 1.0f);
        }
        s128 position = (s128)self->position;
        Vec camera = getPlayerPosition();
        Vec d = __builtin_mips5900_vsub(15, (Vec)position, camera, camera);
        f32 power = (1.0f - __builtin_sqrtf(Vector_dot(d, d)) * (1.0f / 350.0f)) * 0.3f;
        if (power > 0.0f) {
            cameras_shake(power, 2.0f, 0.5f, 20.0f);
            Name rock = D_00715D50;
            vibration_play(0, rock, 1.0f, 0.55f);
        }
        return 1;
    }
    return 0;
}
