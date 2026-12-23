#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the offset multiply and adds. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Inferred from the two model updates, countdown and effect calls. */
struct Names { const char *items[4]; };
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Handle { s16 id, generation; };
struct Object { u8 pad[0x124]; Handle handle; };
struct Model { u8 pad[0x114]; f32 rate; };
struct Actor {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x20];
    s32 state;
    u8 pad64[8];
    f32 delay;
    u8 pad70[8];
    u8 blocked, gap[2], active;
    u8 pad7C[0x64];
    Model *model;
    u8 padE4[0xC4];
    Object *object;
    Actor *other;
    u8 pad1B0[0x1110];
    u8 first[0x7B];
    u8 enabled;
    u8 pad133C[0xE84];
    u8 second[0x180];
    u8 third[0x10];
};

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs without a float conversion. */
    s128 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

extern "C" {
extern const Names D_006C2AF0;
extern const char D_006C1F28[];
extern s32 D_0072C790;
extern u32 D_00698E48;
s32 func_0036F508(void *, s32, s32);
Name Octaword_fromText(const char *);
/* matching device: the definition returns the same register as a float vector. */
s128 func_00359D08();
void *func_00165518(Handle *, const Name *, s128, s128);
void func_0010EFE0(Model *, const char *);
void func_00277118(Model *, s32, f32);
void func_00104470(Actor *, s32);
void func_0010CD14(void *);
void func_00168838(f32, f32);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
void Entity_kill(Object *);
void func_001043E8(Actor *, s32, u8);
void func_0010CD64(void *, f32);

void func_0048AFE0(Actor *p)
{
    s32 index = func_0036F508(&D_00698E48, 0, 4);
    Names names = D_006C2AF0;
    Handle handle;
    if (++D_0072C790 == 8) {
        Name name;
        Name original = Octaword_fromText(names.items[index]);
        name = original;
        Vec position = (Vec)p->position;
        /* matching device: hold the random direction in vf3. */
        register Vec direction asm("vf3") = (Vec)func_00359D08();
        /* matching device: one variable holds the height and then the uniform scale. */
        f32 lane = 20.0f;
        Vec offset = (Vec)vec4(0.0f, lane, 0.0f, 0.0f);
        direction = __builtin_mips5900_vmulf(15, direction, 30.0f, direction);
        Vec point = __builtin_mips5900_vadd(15, position, direction, position);
        lane = 2.0f;
        s128 scale = vec4(lane, lane, lane, 0.0f);
        point = __builtin_mips5900_vadd(15, point, offset, point);
        func_00165518(&handle, &name, (s128)point, scale);
        D_0072C790 = 0;
    }
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0: {
        func_0010EFE0(p->model, D_006C1F28);
        func_0010EFE0(p->other->model, D_006C1F28);
        func_00277118(p->model, 0, 0.5f);
        func_00277118(p->other->model, 0, 0.5f);
        p->active = 0;
        func_00104470(p, 1);
        p->delay = 0.2f;
        func_0010CD14(p->second);
        p->enabled = 1;
        func_0010CD14(p->first);
        func_00168838(2.0f, 0.4f);
        Object *object = p->object;
        if (object) {
            if (func_001651E4(&object->handle))
                func_00165220(&object->handle);
            handle.generation = handle.id = -1;
            object->handle = handle;
            Entity_kill(object);
            p->object = 0;
        }
        break;
    }
    case 1:
        func_0010CD64(p->third, 0.35f);
        func_00104470(p, 1);
        p->delay = 2.0f;
        break;
    case 2:
        p->model->rate = 0.01f;
        p->other->model->rate = 0.01f;
        func_001043E8(p, 13, 1);
        break;
    }
}
}
