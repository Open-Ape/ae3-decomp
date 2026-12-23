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
Handle *func_00165578(Handle *, const Name *, s128);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0020C0F8(f32, f32, f32, f32);
void func_0028FA34(s32, const Name &, f32, f32);
Name Octaword_fromText(const char *);
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
s32 func_00373AE4(Item *);
void func_00373D30(Item *);
Vec func_0037A948(void);
f32 func_0037B960(const char *, f32);
Name func_0037BDC8(const char *, const char *);
void func_0037C0D8(const char *);
f32 func_004748AC(Vec, Vec);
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

extern "C" s32 func_005BE540(Self *self)
{
    func_0037C0D8(D_00715C20);
    if (self->active && self->item) {
        self->life -= func_00373AE4(self->item);
        Item *item = self->item;
        if (item) {
            func_00373D30(item);
            ::operator delete(item);
        }
        self->item = 0;
        self->speed = func_0037B960(D_00715D70, 0.1f);
    }
    bool finished = Finished(self, self->counter);
    bool dead = self->life < 1;
    if (finished || dead) {
        Name effect = func_0037BDC8(D_00715D98, D_00715D88);
        Name key = Octaword_fromText((const char *)&effect);
        Handle handle;
        func_00165578(&handle, &key, self->origin);
        {
            Name sound = func_0037BDC8(D_00715DB0, D_00715DC8);
            func_0036252C(sound, self->origin, 64, 64, 0, 0, 0, 1.0f);
        }
        if (func_001651E4(&handle)) {
            f32 scale = func_0037B960(D_00715DD0, 1.0f);
            *(s128 *)((u8 *)func_001652A8(&handle) + 0x40) = MakeVec4(scale, scale, scale, 1.0f);
        }
        s128 position = (s128)self->position;
        Vec camera = func_0037A948();
        Vec d = __builtin_mips5900_vsub(15, (Vec)position, camera, camera);
        f32 power = (1.0f - __builtin_sqrtf(func_004748AC(d, d)) * (1.0f / 350.0f)) * 0.3f;
        if (power > 0.0f) {
            func_0020C0F8(power, 2.0f, 0.5f, 20.0f);
            Name rock = D_00715D50;
            func_0028FA34(0, rock, 1.0f, 0.55f);
        }
        return 1;
    }
    return 0;
}
