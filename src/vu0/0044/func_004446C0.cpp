/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
// func_004446C0: while the attack is active, looks for objects in front of the actor and sends each of them a hit
// message. A target accepted by func_00221668 also starts the cooldown; a new hit serial is drawn when it runs out.
// Field names are inferred.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Body;
struct Message {
    u128 direction;
    u128 position;
    f32 strength;
    u128 key;
    s64 serial;
    Message() {}
    Message(u128 d, u128 p, f32 s, u128 k, s64 n) : direction(d), position(p), strength(s), key(k), serial(n) {}
};
struct Target {
    struct Methods {
        u8 pad[0x18];
        s32 (*hit)(Target *, Body *, s32, Message *) throw();
    } *vt;
    u8 pad4[0x2C];
    u128 position;
};
struct Hit {
    Target *target;
    s32 part;
};
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
};

/* The base object at +0x10 of the actor. */
struct Body {
    u8 pad[0xF0];
    u128 position, facing;
    u8 gap110[0x10];
    f32 step;
};
struct Actor {
#ifdef VERSION_SCPS_15096
    Body body;
#else
    u8 pad[0x10];
    Body body;
#endif
#ifdef VERSION_SCPS_15096
    u8 gap130[0x140];
#else
    u8 gap140[0x160];
#endif
    f32 cooldown;
    u32 serial;
    u8 gap2A8[0xD48];
    u8 effect[0x1150];
    f32 speed;
    u8 gap2144[0x14];
    bool attacking;
};

extern "C" {
extern s64 D_006A2F28;
extern const u128 D_006B90E0, D_006B90F0;
/* matching device: throw() on the callees keeps an exception cleanup block for the hit list out of the function. The
   parameter types also differ from the definitions: void ** in func_0010CD14, s32 in func_00221668. */
void func_0010CD14(void *) throw();
s32 func_00221668(Target *) throw();
HitList func_0028552C(u128, f32, Body *, s32) throw();
/* matching device: the definition takes an s32 *; throw() as above. */
void func_0044BE94(HitList *) throw();
}

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* matching device: indexing the list twice in a helper keeps the operand order of the address sum. */
static inline void Send(const HitList &hits, s32 i, Body *self, Message *message)
{
    Target *target = hits.data[i].target;
    s32 part = hits.data[i].part;
    target->vt->hit(target, self, part, message);
}

static inline s64 NextSerial() { return D_006A2F28++; }

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }

extern "C" void func_004446C0(Actor *p)
{
    if (p->speed >= 40.0f && p->attacking) {
        HitList hits = func_0028552C(Add(p->body.position, Scale(p->body.facing, 15.0f)), 4.0f, &p->body, 4);
        if (hits.active) {
            for (s32 i = 0; i < hits.count; i++) {
                Target *target = hits.data[i].target;
                if (func_00221668(target)) {
                    Message message(p->body.facing, Add(target->position, Pack(0.0f, 1.0f, 0.0f, 0.0f)), 20.0f, D_006B90E0, p->serial);
                    Send(hits, i, &p->body, &message);
                    func_0010CD14(p->effect);
                    p->cooldown = 1.0f;
                } else {
                    Message message(p->body.facing, p->body.position, 20.0f, D_006B90F0, NextSerial());
                    Send(hits, i, &p->body, &message);
                }
            }
        }
        func_0044BE94(&hits);
    }
    if (p->cooldown >= 0.0f) {
        p->cooldown -= p->body.step;
        if (p->cooldown <= 0.0f) {
            p->cooldown = 0.0f;
            p->serial = (s32)NextSerial();
        }
    }
}
