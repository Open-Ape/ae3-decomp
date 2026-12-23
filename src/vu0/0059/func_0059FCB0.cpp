#include "game/entity/RCCarEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef simd::Octaword Name;
struct Handle { s16 index, serial; };
struct Wall {
    Vec point;
    u8 pad[0x1C];
    u8 hit;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 gap30[0x5C - 0x30];
    f32 height;
    u8 gap60[0xE0 - 0x60];
    s128 facing;
    u8 gapF0[0x3D0 - 0xF0];
    u8 sound[4];
};
struct Owner {
    u8 pad[0x6C];
    Actor *actor;
    u8 gap[0x80 - 0x70];
    RCCarEntity *vehicle;
    s32 timer;
    Handle effects[2];
};

extern "C" {
void *_Znwj(u32) throw();
void func_00165220(Handle *);
void func_00165578(Handle *, const Name *, Vec);
void func_0029023C(Wall *, Vec, Vec, s32, s32, s32);
void func_00338A04(RCCarEntity *, s32);
void func_00349B2C(void *, const char *);
void Octaword_fromText(Name *, const char *);
void RCCarEntity_construct(RCCarEntity *, Owner *, const Name *, Vec, s128);
extern f32 D_00635484;
extern const Name D_0070F420;
extern const char D_0070F440[], D_0070F458[];
}

static inline Vec SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, b); }
static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

/* Replaces the owner's vehicle and returns nonzero when a new one was made. */
extern "C" s32 func_0059FCB0(Owner *self)
{
    if (self->timer > 0)
        return 0;
    if (self->vehicle) {
        func_00338A04(self->vehicle, 0);
        self->vehicle = 0;
        func_00165220(&self->effects[1]);
    }

    Actor *actor = self->actor;
    Vec base = SetY(actor->position, actor->height);
    s128 facing = actor->facing;
    Vec start = Add(base, (Vec)m2c_ee_vec4_bits(0.0f, 8.0f, 0.0f, 0.0f));
    Vec end = Add(start, Scale((Vec)facing, 4.0f));
    Wall hit;
    func_0029023C(&hit, start, end, 0, 0, 0);
    if (hit.hit)
        end = Sub(hit.point, Scale((Vec)facing, 5.0f));

    RCCarEntity *vehicle = (RCCarEntity *)_Znwj(sizeof(RCCarEntity));
    Name name;
    name = D_0070F420;
    RCCarEntity_construct(vehicle, self, &name, end, facing);
    self->vehicle = vehicle;

    Octaword_fromText(&name, D_0070F440);
    Handle handle;
    Handle *out = &handle;
    const Name *key = &name;
    Vec at = end;
    /* matching device: gate the three arguments together so they are set up in register order. */
    __asm__("" : "+r"(out), "+r"(key), "+r"(at));
    func_00165578(out, key, at);
    func_00349B2C(self->actor->sound, D_0070F458);
    self->timer = (s32)(D_00635484 * 50.499996f * 0.016666666f);
    return 1;
}
