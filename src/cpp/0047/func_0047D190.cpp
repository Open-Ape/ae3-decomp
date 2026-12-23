#include "common.h"

/* Inferred from the state and timer tests common to these handlers. */
struct Object {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x28];
    void *other;
    u8 gap12C[0x54];
    u8 first[0xE0], second[0x1C0], third[0x390];
    s128 point;
};

struct Name { s128 x, y; };
struct Params { s128 dir, pos; f32 amount; s128 extra; s64 serial; };
struct Target;
struct Slots { u8 pad[0x18]; s32 (*notify)(Target *, Object *, s32, const Params &); };
struct Target { Slots *vt; };

extern "C" {
extern s32 D_0072C730;
extern s64 D_006A2F28;
extern const char D_006C00D0[], D_006C0100[], D_006BFB40[];
void func_00104470(Object *, s32);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
Target *getPlayer();
void func_0010EFE0(void *, const char *);
void func_00104434(Object *, s32);
void func_00108990(const char *, f32);
void Octaword_fromText(Name *, const char *);
Object *entities_find_0020B130(const Name &);
void func_001043E8(Object *, s32, u8);

/* matching device: inline the post-increment to preserve the load and store order. */
static inline s64 NextSerial() { return D_006A2F28++; }

void func_0047D190(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        func_00104470(p, 1);
        D_0072C730 = 0;
        break;
    case 1:
        func_00104470(p, 1);
        func_0010CD64(p->first, 2.5f);
        func_0010CD64(p->second, 2.5f);
        func_0010D080(p->second, p->point);
        func_0010CD64(p->third, 2.5f);
        p->timer = 3.0f;
        break;
    case 2: {
        Target *target = getPlayer();
        Params params;
        params.dir = 0;
        params.pos = 0;
        params.amount = 10.0f;
        params.extra = 0;
        params.serial = NextSerial();
        target->vt->notify(target, p, 0, params);
        func_0010EFE0(p->other, D_006BFB40);
        if (D_0072C730 < 5)
            func_00104434(p, 1);
        else
            func_00104470(p, 1);
        ++D_0072C730;
        break;
    }
    case 3: {
        /* matching device: keep the unused name slot preceding the shared lookup buffer. */
        Name spare;
        Name key;
        func_00108990(D_006C00D0, 2.0f);
        Octaword_fromText(&key, D_006C0100);
        if (entities_find_0020B130(key)->state != 2) {
            Octaword_fromText(&key, D_006C0100);
            func_001043E8(entities_find_0020B130(key), 2, 1);
        }
        func_00104470(p, 1);
        break;
    }
    }
}
}
