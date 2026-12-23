#include "game/entity/boss_bossBase.h"

typedef int Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
/* Layout inferred from the position, the two embedded components and the message copy. */
struct boss_ThrowObject_006A4900 : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    u128 velocity;
    u8 pad140[0x24];
    s32 value;
    f32 f168;
    u8 pad16C[0x14];
    Hit hit;
    u8 part[0x410];
    f32 f5E0, f5E4, f5E8, f5EC, f5F0;
    u8 pad5F4[12];
    u8 ctrl[0xE0], track[0x80];

    boss_ThrowObject_006A4900();
};
struct Data { u8 pad[0x20]; f32 f20, f24, f28; };

extern "C" {
extern u8 boss_ThrowObject_006A4900_vtable[];
extern const char D_006BCCB8[], D_006BD840[], D_006BD320[], D_006BD448[], D_006BD450[];
extern s64 D_006A2F28;
void boss_bossBase_construct_base(boss_ThrowObject_006A4900 *, const Name &, Vec, s32);
Name func_0046B03C(boss_ThrowObject_006A4900 *);
void func_001043E8(boss_ThrowObject_006A4900 *, s32, s32);
void *func_00103E60(boss_ThrowObject_006A4900 *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, boss_ThrowObject_006A4900 *, const char *, s32, s32);
void func_0010D6D4(void *, boss_ThrowObject_006A4900 *, const char *, s32);
void func_00108EB0(void *);
s32 func_001C1AE0();
s32 func_00246F88(const char *, s32);
s32 func_0010B1AC();
Data *func_001C1A78(s32, s32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void boss_ThrowObject_006A4900_construct(boss_ThrowObject_006A4900 *p, u128 position, s32 value)
{
    f32 zero = 0.0f;
    Vec pair;
    /* matching device: share the packed zero pair between all three vectors. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    Vec initial = __builtin_mips5900_ppacw(pair, pair);
    boss_bossBase_construct_base(p, func_0046B03C(p), initial, 6);
    *(void **)p = boss_ThrowObject_006A4900_vtable;
    p->value = value;
    *(u128 *)&p->hit.direction = 0;
    *(u128 *)&p->hit.position = 0;
    p->hit.power = 0.0f;
    p->hit.kind = 0;
    p->hit.serial = nextSerial();
    func_00108EB0(p->part);
    func_0010D3DC(p->ctrl);
    func_0010D530(p->track);
    func_0010D13C(p->ctrl, p, D_006BCCB8, 0, 16);
    func_0010D6D4(p->track, p, D_006BD840, 0);

    s32 index = func_00246F88(D_006BD320, func_001C1AE0());
    Data *data = func_001C1A78(index, func_0010B1AC());
    *(u128 *)&p->origin = position;
    p->f5E8 = data->f20;
    p->f5EC = data->f28;
    p->f5E0 = data->f24;
    p->f7A = true;
    Vec zw;
    /* matching device: place the speed in the Z lane before combining the pairs. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(p->f5EC));
    Vec velocity = __builtin_mips5900_ppacw(zw, pair);
    p->velocity = (u128)velocity;
    p->f5F0 = 0.5f;
    p->f5E4 = 10.0f;
    p->f168 = 150.0f;
    p->scenery = func_00103E60(p, D_006BD448, D_006BD450);
    func_001043E8(p, 1, 1);

    Hit msg;
    Vec xy;
    /* matching device: pack the unit Y direction with the saved zero word. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(1.0f), "r"(zero));
    Vec direction = __builtin_mips5900_ppacw(pair, xy);
    *(u128 *)&msg.direction = (u128)direction;
    *(u128 *)&msg.position = *(u128 *)&p->origin;
    msg.power = 20.0f;
    msg.kind = 0;
    msg.serial = nextSerial();
    p->hit = msg;
}
