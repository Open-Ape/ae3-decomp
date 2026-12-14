#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline u128 Splat(f32 x)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return Q(__builtin_mips5900_ppacw(pair, pair));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Model {
    u8 pad[0x50];
    Vec4 position;
};
struct Item;
struct Actor {
    u8 pad[0xE0];
    Model *model;
    u8 gap[0x1C];
    Vec4 position, scale;
    u8 gap120[0x24];
    Item *item;
};

extern "C" void func_00275BC4(void *);
struct Item {
    ~Item() { func_00275BC4(this); }
};

extern "C" {
f32 func_001044B8(void *, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_002762BC(Model *, s32);
void func_00276598(Model *, f32);
void func_0027651C(void *, s32);
void func_00103DD8(void *);
void func_0020AF68(void *);
void func_0010CD9C(void *);
void func_0010ACA8(void *);
void func_0010B094(void *, s32);

void func_00495814(Actor *self)
{
    f32 time = func_001044B8(self, 0);
    if (time < 0.3f) {
        f32 amp;
        f32 angle = func_0036DA14(time * 5.235987f) * 6.2831855f;
        amp = 0.25f;
        f32 x = 1.25f - func_0036DBF4(angle) * amp;
        f32 y = func_0036DBF4(angle) * amp + 0.75f;
        self->scale = MakeVec4(x, y, x, 1.0f);
    } else if (time < 0.9f) {
        self->scale = Splat(1.0f);
    } else if (time < 1.3f) {
        func_002762BC(self->model, 11);
        f32 angle = (time - 0.9f) * 3.9269905f;
        f32 side = func_0036DBF4(angle);
        f32 x = side * side * 0.5f;
        f32 vertical = func_0036DBF4(angle);
        f32 y = 4.0f - vertical * vertical * 3.0f;
        self->scale = MakeVec4(x, y, x, 1.0f);
        func_00276598(self->model, (1.0f - func_0036DBF4(angle)) * 25.132742f);
        self->position = self->model->position;
    } else {
        func_0027651C(self->model, 0);
        func_00103DD8(self);
        if (self->item) {
            delete self->item;
            self->item = 0;
        } else {
            self->item = 0;
        }
        func_0010CD9C((u8 *)self + 0x2470);
        func_0010ACA8((u8 *)self + 0x1C0);
        func_0010B094((u8 *)self + 0x470, 0);
        func_0020AF68(self);
    }
}
}
