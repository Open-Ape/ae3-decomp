#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
struct Message {
    u128 direction, position;
    f32 scale;
    u128 key;
    s64 serial;
};

/* Layout inferred from the position, the two embedded components and the message copy. */
struct Actor {
    void *vt;
    u8 pad4[0x76];
    bool enabled;
    u8 pad7B[0x61];
    void *model;
    u8 padE0[0x10];
    u128 position;
    u8 pad100[0x30];
    u128 velocity;
    u8 pad140[0x24];
    s32 value;
    f32 f168;
    u8 pad16C[0x14];
    Message message;
    u8 part[0x410];
    f32 f5E0, f5E4, f5E8, f5EC, f5F0;
    u8 pad5F4[12];
    u8 ctrl[0xE0], track[0x80];
};
struct Data { u8 pad[0x20]; f32 f20, f24, f28; };

extern "C" {
extern u8 D_006A4900[];
extern const char D_006BCCB8[], D_006BD840[], D_006BD320[], D_006BD448[], D_006BD450[];
extern s64 D_006A2F28;
void func_00103AB0(Actor *, const Name &, Vec, s32);
Name func_0046B03C(Actor *);
void func_001043E8(Actor *, s32, s32);
void *func_00103E60(Actor *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, Actor *, const char *, s32, s32);
void func_0010D6D4(void *, Actor *, const char *, s32);
void func_00108EB0(void *);
s32 func_001C1AE0();
s32 func_00246F88(const char *, s32);
s32 func_0010B1AC();
Data *func_001C1A78(s32, s32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void func_00469ACC(Actor *p, u128 position, s32 value)
{
    f32 zero = 0.0f;
    Vec pair;
    /* matching device: share the packed zero pair between all three vectors. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    Vec initial = __builtin_mips5900_ppacw(pair, pair);
    func_00103AB0(p, func_0046B03C(p), initial, 6);
    p->vt = D_006A4900;
    p->value = value;
    p->message.direction = 0;
    p->message.position = 0;
    p->message.scale = 0.0f;
    p->message.key = 0;
    p->message.serial = nextSerial();
    func_00108EB0(p->part);
    func_0010D3DC(p->ctrl);
    func_0010D530(p->track);
    func_0010D13C(p->ctrl, p, D_006BCCB8, 0, 16);
    func_0010D6D4(p->track, p, D_006BD840, 0);

    s32 index = func_00246F88(D_006BD320, func_001C1AE0());
    Data *data = func_001C1A78(index, func_0010B1AC());
    p->position = position;
    p->f5E8 = data->f20;
    p->f5EC = data->f28;
    p->f5E0 = data->f24;
    p->enabled = true;
    Vec zw;
    /* matching device: place the speed in the Z lane before combining the pairs. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(p->f5EC));
    Vec velocity = __builtin_mips5900_ppacw(zw, pair);
    p->velocity = (u128)velocity;
    p->f5F0 = 0.5f;
    p->f5E4 = 10.0f;
    p->f168 = 150.0f;
    p->model = func_00103E60(p, D_006BD448, D_006BD450);
    func_001043E8(p, 1, 1);

    Message msg;
    Vec xy;
    /* matching device: pack the unit Y direction with the saved zero word. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(1.0f), "r"(zero));
    Vec direction = __builtin_mips5900_ppacw(pair, xy);
    msg.direction = (u128)direction;
    msg.position = p->position;
    msg.scale = 20.0f;
    msg.key = 0;
    msg.serial = nextSerial();
    p->message = msg;
}
