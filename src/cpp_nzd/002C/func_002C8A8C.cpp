/* matching device: -mno-check-zero-division retains the EE remainder operation. */
#include "common.h"

/* Braking run: the speed ramps up to 12.5, a random engine sound plays every quarter second, and the progress grows
   until it reaches 100. Field roles are inferred from this handler and its neighbours. */
typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack each pair of scalar components in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Name { u128 lo, hi; };
struct SoundList { const char *names[3]; };
struct Self {
    u128 position;
    u8 pad10[0x200];
    f32 angle, angleRate;
    u8 pad218[0xC];
    f32 progress;
    union { f32 speed; s32 speedBits; };
    u8 pad22C[8];
    f32 delay;
    u8 pad238[4];
    f32 timer;
    u8 pad240[0x44];
    s32 flags, state;
    u8 pad28C[8];
    s32 count;
    f32 soundTimer;
    s32 loop;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
extern const char D_006FAF88[]; /* MGS_ms_drill_sart_LP */
extern const char D_006FB188[]; /* MGS_ms_brake */
extern const SoundList D_006FB178;
void func_002C66A4(Self *);
void func_002C773C(Self *, s32, f32);
void func_002CA28C(Self *, u128, f32);
void Octaword_fromText(Name *, const char *);
void func_003622A8(s32, s32);
s32 func_0036252C(const Name *, u128, s32, s32, s32, s32, s32, f32);
u32 func_0036F444(void *);

void func_002C8A8C(Self *self)
{
    func_002C773C(self, 0x00010010, 0.8f);
    func_002C66A4(self);

    s32 full = 0;
    self->flags |= 1;
    self->timer += 1.0f;
    self->speed += (self->timer * 0.0625f <? 1.0f) * 1.5f;
    if (self->speed > 12.5f) {
        self->speed = 12.5f;
        full = 1;
    }

    self->soundTimer += D_00635488;
    if (self->soundTimer >= 0.25f) {
        SoundList list = D_006FB178;
        u32 index = (func_0036F444(D_00698E48) >> 16) % 3;
        self->soundTimer -= 0.25f;
        Name name;
        Octaword_fromText(&name, list.names[index]);
        func_0036252C(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }

    if (full || self->delay > 0.0f || self->progress + self->speed >= 100.0f) {
        self->progress += self->speed;
        if (self->progress >= 100.0f) {
            self->progress = 100.0f;
            self->state = 0x26;
            self->timer = 0.0f;
        } else {
            /* matching device: clear the speed as a word so that both lanes below read it back. */
            self->speedBits = 0;
            self->timer = 0.0f;
            self->count = 0;
            self->state = 4;
            func_002CA28C(self, MakeVec4(self->speed, self->speed, -60.0f, 1.0f), 6.0f);
            self->angle = 0.34906581f;
            self->angleRate = 0.01f;
            func_003622A8(self->loop, 1);
            /* matching device: reserve the first name slot of the frame. */
            Name reserved;
            Name name;
            Octaword_fromText(&name, D_006FAF88);
            self->loop = func_0036252C(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
            Octaword_fromText(&name, D_006FB188);
            func_0036252C(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        }
    } else {
        self->speed -= 0.04f;
    }
}
}
