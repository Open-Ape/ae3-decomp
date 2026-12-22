/* matching device: -mvu0-use-vf1-vf31 enables the vector sums and -fforce-addr keeps the three pose addresses. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Layout inferred from the calls and field accesses. Names are guesses. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Pose { s128 pos; s128 rotation, scale; u8 pad30[0x40]; };
struct Item {
    virtual void slot0() = 0;
    virtual s32 update(void *) = 0;
    u8 pad4[0xC], body[4];
};
/* The one-byte wrapper keeps the flag in a byte register, as in retail. */
struct Flag { bool on; };
struct Self {
    u8 pad0[0x19C];
    f32 rate;
    u8 pad1A0[0x70];
    Pose first, second, third;
    Vec offset, step;
    s32 ticks;
    u8 sound[0xC];
    u8 pad390[0x30];
    Matrix local;
    Matrix world;
    u8 pad440[4];
    f32 timer;
    Item *item;
    u8 pad44C;
    Flag active, last;
    bool changed;
    u8 pad450[0x20];
    bool animated;
    s32 state;
    f32 blend;
};

extern "C" {
extern const Name D_00716750, D_00716770, D_00716790, D_007167B0;
extern const char D_007167D0[], D_007167D8[], D_007167E0[];
extern f32 D_00635488;
void func_0037A738(f32 *, f32);
void func_005C52B0(Self *);
void func_00378D5C(void *);
void func_0037A7D0(const Name &);
Matrix func_0037F978(void *, const Matrix *);
Matrix *func_0037FF10(void *);
Matrix *func_0037FF04(void *);
void func_0037F8F4(void *, f32);
Vec *func_0037FEF8(void *);
/* matching device: the definition takes a quadword and a variable argument list. A vector argument keeps the sums in vf2 and vf3. */
void func_0037A598(Vec, const char *);
void func_00379EF8(Pose *, s128, s32);
s32 func_0037A7AC();
void func_00379864(Pose *);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs without a float conversion. */
    s128 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

extern "C" void func_005C4B50(Self *p)
{
    ++p->ticks;
    func_0037A738(&p->timer, 1.0f);
    func_005C52B0(p);
    if (p->item)
        p->item->update(p->item->body);
    func_00378D5C(p->sound);

    Flag now = p->active;
    if (now.on != p->last.on && now.on == 1)
        p->changed = 1;
    else
        p->changed = 0;
    p->last = now;
    if (now.on && !(p->ticks & 3)) {
        Name first = D_00716750;
        func_0037A7D0(first);
        Name second = D_00716770;
        func_0037A7D0(second);
        Name third = D_00716790;
        func_0037A7D0(third);
    }
    if (p->changed) {
        Name name = D_007167B0;
        func_0037A7D0(name);
    }
    void *model = p->pad390;
    p->active.on = 0;
    func_0037F978(model, &p->local);
    p->world = *func_0037FF10(model);
    p->local = *func_0037FF04(model);
    switch (p->state) {
    case 0:
        if (p->animated)
            p->blend += D_00635488 * p->rate;
        if (p->blend > 1.0f) {
            p->blend = 1.0f;
            p->state = 1;
        }
        break;
    case 1:
        if (p->animated)
            p->blend -= D_00635488 * p->rate;
        if (p->blend < 0.0f) {
            p->blend = 0.0f;
            p->state = 0;
        }
        break;
    }
    func_0037F8F4(model, p->blend);
    Vec origin = *func_0037FEF8(model);
    Vec point = __builtin_mips5900_vadd(15, origin, p->offset, origin);
    Vec end = __builtin_mips5900_vadd(15, point, p->step, point);
    p->first.pos = (s128)origin;
    p->second.pos = (s128)point;
    p->third.pos = (s128)end;
    func_0037A598(origin, D_007167D0);
    s128 color = vec4(1.0f, 1.0f, 0.0f, 1.0f);
    func_00379EF8(&p->first, color, 0);
    func_0037A598((Vec)p->first.pos, D_007167D8);
    func_00379EF8(&p->second, color, 0);
    func_0037A598((Vec)p->first.pos, D_007167E0);
    func_00379EF8(&p->third, color, 0);
    if (func_0037A7AC()) {
        Pose pose;
        func_00379864(&pose);
        pose.pos = (s128)*func_0037FEF8(model);
        pose.scale = vec4(50.0f, 50.0f, 50.0f, 1.0f);
        func_00379EF8(&pose, color, 0);
    }
}
