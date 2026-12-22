/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Builds the player: body and command tables, start cameras, starting state, then the saved position, weapons and
 * items. Names are inferred. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The copy reads plain quadwords and writes union members. The two alias sets give the retail store order. */
struct Name {
    union {
        u128 bits;
        char first;
    } part[2];

    Name() {}
    Name(const Name &other) { copy((const u128 *)&other); }
    void operator=(const Name &other) { copy((const u128 *)&other); }
    void copy(const u128 *source)
    {
        part[0].bits = source[0];
        part[1].bits = source[1];
    }
};

/* A vector passed by reference, in a stack temporary of its own. */
struct Vec4 {
    Vec v;
    Vec4(Vec a) { v = a; }
};

struct Body;
struct Command { const void *vtable; Body *body; };
struct Handle { u16 id, generation; };
struct Effect { s128 rows[4]; Handle handle; s32 state; };

/* The body starts 0x70 bytes into the player. Names follow the spawn, camera and save data writes. */
struct Player {
    const void *vtable;
    u8 pad4[0x2C];
    s128 spawn;
    u8 pad40[0x18];
    Command first, second;
    u8 pad68[8];
    u8 body[0x180];
    Effect effect;
    s16 items[16];
    Name clip;
    s128 position, direction;
    u8 pad2A0[0x30];
    s128 ground;
    Vec offset, surface;
    s128 start[3], checkpoint[2];
    u8 pad350[0x414];
    s32 flags;
    u8 pad768[0x10];
    s32 weapon, item;
    s32 voice;
    u8 pad784[8];
    f32 counter;
    u8 pad790[0x10];
    f32 fall;
    u8 pad7A4[4];
    f32 height;
    u8 pad7AC[4];
    void (*handler)();
    u8 pad7B4[12];
#ifdef VERSION_SCPS_15096
    bool hasStart, hasCheckpoint;
    u8 pad7C2[10];
    Player *owner;
    u8 pad7D0[0x20];
#else
    f32 scale;
    bool hasStart, hasCheckpoint;
    u8 pad7C6[14];
    Player *owner;
    u8 pad7D8[0x28];
#endif
    s32 stage;
};

struct StartQuery {
    const void *vtable;
    s128 values[3];
    bool found;
};
struct CheckpointQuery {
    const void *vtable;
    s128 values[2];
    bool found;
};
struct SaveState {
    u8 pad[0x10];
    s32 ammo[3], weapon, item;
    u8 pad24[8];
    s32 radar;
};

extern "C" {
extern const char D_007003E0[], D_007003F0[], D_00700400[];
extern const Name D_007001C0, D_007001E0, D_00700200, D_00700220, D_00700240, D_00700260;
extern const Name D_00700280, D_007002A0, D_007003C0;
extern const void *const D_006B07E8[], *const D_006B0860[], *const D_006B0850[];
extern const void *const D_006B0838[], *const D_006B0820[], *const D_006A31D0[];
extern s32 D_00635480;
extern void *D_00693D28, *D_00649D60;
extern SaveState D_00693A28;
void func_0020AE70(Player *, const char *, s32, s32, s32);
void func_0035AB88(Name *, const char *);
void func_0054FED8(void *, Player *, s128, s128, const Name *, const Name *);
void func_00221650(Player *);
s32 func_00221728();
void *func_002BD224(s32);
void *func_0020B8F0(void *);
void func_0020BC3C(void *, s32, f32);
void func_002BD450(s128 from, s128 ahead, s128 up);
void func_002BD2A0(Name, const Vec4 &from, const Vec4 &ahead, const Vec4 &up, u16);
void func_002BD378(Name, s32);
void func_002DD880();
void func_002E8230(void *, s32, s32);
void func_0054FD28(Effect *, void *, s32);
void func_0027242C(void *, void *);
void func_002CC9CC(Name, const s128 *, const s128 *);
void func_002C5090();
s32 func_002C5D4C();
u8 *func_002C3218(s32, s32 *, s32 *, s16 *);
s32 func_002BFC60(s128, s128, u32, u32, s32, f32);
void func_002C3EE0();
void func_002E9D04(void *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec vec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: pack the two float components into the low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline void restoreItems(Player *self, s32 first, s32 second, s32 third)
{
    self->items[3] = first;
    self->items[6] = second;
    self->items[9] = third;
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the rotated Y lane as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

extern "C" void func_0054F7E4(Player *self, s32 parent, s128 position, s128 direction)
{
    s128 unused[6]; /* retail reserves these 0x60 stack bytes and never uses them */
    func_0020AE70(self, D_007003E0, sizeof(Player), parent, 2);
    void *body = self->body;
    self->vtable = D_006B07E8;
    self->first.vtable = D_006B0860;
    self->first.body = (Body *)body;
    self->second.vtable = D_006B0850;
    self->second.body = (Body *)body;
    {
        Name model, name;
        func_0035AB88(&model, D_007003F0);
        func_0035AB88(&name, D_00700400);
        func_0054FED8(body, self, position, direction, &model, &name);
    }
#ifndef VERSION_SCPS_15096
    if (D_00635480 == 1)
        self->scale = 1.1999999f;
#endif
    D_00693D28 = body;
    func_00221650(self);
#ifdef VERSION_SCPS_15096
    self->spawn = position;
#else
    *(Vec *)&self->spawn = (Vec)position;
#endif
    void *camera = func_002BD224(func_00221728());
    func_0020B8F0(camera);
    func_0020BC3C(camera, 0, 0.0f);

    Vec pos = (Vec)position;
    {
        Vec up = vec4(0.0f, -1.0f, 0.0f, 0.0f);
        Vec ahead = add(pos, vec4(0.0f, 20.0f, -50.0f, 0.0f));
        Vec from = add(pos, vec4(0.0f, 10.0f, 0.0f, 0.0f));
        func_002BD450((s128)from, (s128)ahead, (s128)up);
    }
    func_002BD2A0(D_007001C0, add(pos, vec4(0.0f, 10.0f, 0.0f, 0.0f)), add(pos, vec4(0.0f, 20.0f, -50.0f, 0.0f)),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x80);
    func_002BD2A0(D_007001E0, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x30);
    func_002BD2A0(D_00700200, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x2F);
    func_002BD2A0(D_00700220, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x40);
    func_002BD2A0(D_00700240, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x38);
    func_002BD2A0(D_00700260, vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f),
                  vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x34);
    func_002BD378(D_00700280, 0);

    self->position = position;
    self->direction = direction;
    self->clip = Name(D_007002A0);
    self->handler = func_002DD880;
    self->flags = 16;
    self->offset = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    self->height = getY(position);
    self->ground = position;
    self->surface = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    self->fall = 0.0f;
    self->counter = 0.0f;
    self->owner = self;
    func_002E8230(body, 1, 0);
    func_0054FD28(&self->effect, body, 0);
    {
        StartQuery query;
        query.vtable = D_006A31D0;
        query.vtable = D_006B0838;
        query.found = false;
        func_0027242C(D_00649D60, &query);
        if (query.found) {
#ifdef VERSION_SCPS_15096
            self->hasStart = true;
            s128 second = query.values[1];
            /* matching device: the empty loops keep the loads and stores of the three rows apart. */
            while (0) {}
            self->start[0] = query.values[0];
            self->start[1] = second;
            while (0) {}
            self->start[2] = query.values[2];
#else
            self->start[0] = query.values[0];
            self->start[1] = query.values[1];
            /* matching device: load the third row after the first two are stored. */
            while (0) {}
            self->start[2] = query.values[2];
            self->hasStart = true;
#endif
        }
        query.vtable = D_006A31D0;
    }
    {
        CheckpointQuery query;
        query.vtable = D_006A31D0;
        query.vtable = D_006B0820;
        query.found = false;
        func_0027242C(D_00649D60, &query);
        if (query.found) {
            self->checkpoint[0] = query.values[0];
            self->checkpoint[1] = query.values[1];
            self->hasCheckpoint = true;
        }
        query.vtable = D_006A31D0;
    }
    SaveState *state = &D_00693A28;
    if (!state->radar)
        func_002CC9CC(D_007003C0, &self->position, &self->direction);
    func_002C5090();
    self->stage = func_002C5D4C();
    func_002C3218(self->stage, &self->item, &self->weapon, self->items);
    self->voice = func_002BFC60(0, 0, 0xFF2040FF, 0x800000FF, 4, 0.1f);
    func_002C3EE0();
    restoreItems(self, state->ammo[0], state->ammo[1], state->ammo[2]);
    self->item = state->weapon;
    self->weapon = state->item;
    func_002E9D04(body);
}
