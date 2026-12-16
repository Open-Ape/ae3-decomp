#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two pairs of raw float lanes before interleaving */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Manager {};
struct Group {
    void *items;
    s32 count, index;
    void *data;
    s32 a, b, c;
};

struct State {
    u8 pad[0x1D8];
    Group *group;
    f32 time;
    v4si origin, position, scale;
    u8 pad210[0x20];
    u8 active;
};

extern "C" {
extern Manager *D_006A3320;
extern char D_006DBB10[], D_006DBB20[], D_006DBB28[];
extern const s32 D_00649DC4;
s32 func_0038FCC4(Manager *, const char *, const char *, const char *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038E364(Group *, s32);
void func_0038DAF0(Group *, f32);
void func_0038E0F4(Group *, s32);
}

/* matching device: take the low lane of a packed float vector */
static inline f32 GetX(v4si v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=&r"(x) : "r"(v));
    return x;
}

static inline Manager *GetManager()
{
    if (!D_006A3320)
        D_006A3320 = new Manager;
    return D_006A3320;
}

extern "C" void func_004CAB4C(State *s, v4si size)
{
    if (s->active && func_0038FCC4(GetManager(), D_006DBB10, D_006DBB20, D_006DBB28)) {
        Group *g = new Group;
        g->items = 0;
        g->index = 0;
        g->count = 0;
        g->data = 0;
        g->a = 0;
        g->b = 0;
        s->group = g;
        func_0038D2DC(g, func_0038FCC4(GetManager(), D_006DBB10, D_006DBB20, D_006DBB28));
        func_0038D610(g, 12);
        func_0038E364(s->group, 2);
        func_0038DAF0(s->group, 0.0f);
        func_0038E0F4(s->group, 5);
        s->time = 0;
        f32 width = 512.0f;
        v4si scale = Vec4(GetX(size) / width, GetX(__builtin_mips5900_prot3w(size)) / D_00649DC4, 1.0f, 1.0f);
        s->position = Vec4(-0.85f, -0.8f, 0.0f, 0.0f);
        s->scale = scale;
    }
}
