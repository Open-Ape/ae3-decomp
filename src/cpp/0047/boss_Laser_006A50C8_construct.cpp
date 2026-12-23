// boss_Laser_006A50C8_construct: constructor of the object class whose vtable is boss_Laser_006A50C8_vtable. It
// names the object, gives it a lifetime from the level data, prepares an upward message at its position and starts
// its four effect parts.
#include "game/entity/boss_bossBase.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline Vec makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy;
    /* matching device: keep the shared zero pair in s1 across the part constructors. */
    register Vec zw asm("s1");
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };

extern "C" s64 D_006A2F28;
static inline s64 nextSerial() { return D_006A2F28++; }

/* A Hit with its vectors as integers. */
struct Message {
    s128 direction;
    s128 position;
    f32 scale;
    s128 key;
    s64 serial;
    Message(s128 dir, s128 pos, f32 s) : direction(dir), position(pos), scale(s), key(0), serial(nextSerial()) {}
};

struct Part { u8 pad[0xE0]; };

/* Offsets inferred from the embedded message and the four consecutive part constructors. */
struct boss_Laser_006A50C8 : boss_bossBase {
    u8 pad124[0x150 - 0x124];
    f32 f150, f154, f158;
    s32 value;
    Message message;
    f32 lifetime;
    u8 pad1B4[12];
    Part first, second, third, fourth;

    boss_Laser_006A50C8();
};

struct Data { u8 pad[0x54]; f32 f54; };

extern "C" {
extern u8 boss_Laser_006A50C8_vtable[];
extern const char D_006C0298[], D_006C03D0[], D_006C0828[], D_006C0D10[];
extern const char D_006C0D20[], D_006C0D30[], D_006C0D40[], D_006C0D50[];
void boss_bossBase_construct_base(boss_Laser_006A50C8 *, const Name &, Vec, s32);
Name Octaword_fromText(const char *);
void func_001043E8(boss_Laser_006A50C8 *, s32, s32);
void *func_00103E60(boss_Laser_006A50C8 *, const char *, const char *);
void func_0010D3DC(Part *);
void func_0010D13C(Part *, boss_Laser_006A50C8 *, const char *, s32, s32);
void func_0010CEF4(Part *, s32);
void func_0010CD14(Part *);
s32 func_001C2AD0(void);
s32 func_00246F88(const char *, s32);
Data *func_001C2A68(s32, s32);
void boss_Laser_006A50C8_construct(boss_Laser_006A50C8 *self, s32 value);
}

void boss_Laser_006A50C8_construct(boss_Laser_006A50C8 *self, s32 value)
{
    Vec zero = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C0828), zero, 6);
    *(void **)self = boss_Laser_006A50C8_vtable;
    self->value = value;
    self->message.direction = 0;
    self->message.position = 0;
    self->message.scale = 0.0f;
    self->message.key = 0;
    self->message.serial = nextSerial();
    func_0010D3DC(&self->first);
    func_0010D3DC(&self->second);
    func_0010D3DC(&self->third);
    func_0010D3DC(&self->fourth);

    self->lifetime = func_001C2A68(func_00246F88(D_006C03D0, func_001C2AD0()), 0)->f54;
    self->scenery = func_00103E60(self, D_006C0298, D_006C0D10);
    self->f158 = self->lifetime;
    self->f150 = 1.0f;
    self->f154 = 0.0f;
    Vec up = makeVec4(0.0f, 1.0f, 0.0f, 0.0f);
    Message message((s128)up, *(s128 *)&self->origin, 20.0f);
    self->message = message;

    func_0010D13C(&self->first, self, D_006C0D20, 0, 16);
    func_0010CEF4(&self->first, 1);
    func_0010CD14(&self->first);
    func_0010D13C(&self->second, self, D_006C0D30, 1, 16);
    func_0010CEF4(&self->second, 1);
    func_0010CD14(&self->second);
    func_0010D13C(&self->third, self, D_006C0D40, 0, 48);
    func_0010CEF4(&self->third, 1);
    func_0010CD14(&self->third);
    func_0010D13C(&self->fourth, self, D_006C0D50, 0, 16);
    func_0010CEF4(&self->fourth, 1);

    func_001043E8(self, 1, 1);
}
