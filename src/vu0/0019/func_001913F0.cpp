/* matching device: -mvu0-use-vf1-vf31 enables the VU0 translation. */
#include "m2c_ee_packed.h"
#include "common.h"

namespace {
/* Hit fields inferred from the five-quadword copy and the duplicate check. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History { Hit entry[8]; s32 next; };
struct Name { s128 lo, hi; };
struct Matrix { s128 row[4]; };
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    bool active;
};
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x1C];
    void *effect;
    u8 pad20[0xC];
    Body *body;
    s32 bone;
    u8 pad34[0x4C];
    s128 offset;
    u8 pad90[0x20];
    History hits;
    Hit last;
    u8 pad390[0x20];
    s32 mode;
    u8 pad3B4[0x230];
    u8 timer[0x20];
    s32 count;
    u8 state[0x13C];
    f32 health;
};
}

extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00221668(s32);
Matrix *func_00275FF8(Body *);
void func_0020D1B0(void **, s32, s32, s128, s128, s128);
/* matching device: the call passes a position as well; the matched definition does not name it. */
s32 func_0020C62C(void *, s128, s128, f32, f32);
extern const Name D_006D1750, D_006D1770;
void func_00277DA8(Matrix *, Body *, s32);
s32 func_00275F78(Body *, Matrix *);
void func_00190A50(const Name *, s128, f32);
s32 func_0018BD84(void *, s32);
void func_0017F138(void *, f32);
s32 func_0018B5E8(void *, s32);
}

static inline s128 clearW(s128 xyz)
{
    s128 pair;
    /* matching device: pack Z with a zero W while preserving X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(xyz));
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), xyz);
}

extern "C" s32 func_001913F0(Actor *p, void *owner, void *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!func_001807B8(source))
        return 0;

    p->last = *hit;
    p->health -= hit->amount;
    Matrix transform;
    Name name;
    if (p->health <= 0.0f) {
        Body *body = p->body;
        body->active = 0;
        func_00277DA8(&transform, body, p->bone);
        Vec pos = (Vec)transform.row[3];
        transform.row[3] = (s128)__builtin_mips5900_vsub(15, pos, (Vec)clearW(p->offset), pos);
        func_00275F78(p->body, &transform);
        s128 posn = p->body->position;
        name = D_006D1750;
        func_00190A50(&name, posn, 1.0f);
        s128 direction = p->body->direction;
        func_0020D1B0(&p->effect, 0, 0, func_00275FF8(p->body)->row[3], direction, p->offset);
        if (!func_00221668((s32)source)) {
            void *effect = p->effect;
            if (effect)
                {
                s128 position = func_00275FF8(p->body)->row[3];
                func_0020C62C(effect, hit->direction, position, 0.1f, 1.0f);
            }
        }
        func_0018BD84(owner, 5);
    } else {
        s128 posn = p->body->position;
        name = D_006D1770;
        func_00190A50(&name, posn, 1.0f);
        if (p->mode) {
            func_0018BD84(owner, 4);
        } else {
            p->count = 0;
            func_0017F138(p->timer, 0.5f);
            func_0018B5E8(p->state, 3);
        }
    }
    return 1;
}
