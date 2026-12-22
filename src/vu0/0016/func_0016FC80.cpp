/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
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
typedef float Vec __attribute__((vector_size(16)));
struct Matrix { s128 row[4]; };
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    u8 active;
};
struct Settings { u8 pad[0x23C]; f32 extra; };
struct Source { u8 pad[0x10]; s128 name; };
struct Actor {
    u8 pad[0x10];
    void *effect, *secondary;
    u8 pad18[0x18];
    Settings *settings;
    Body *body;
    u8 pad38[0x38];
    s128 position;
    u8 pad80[0xE0];
    History hits;
    Hit last;
    u8 pad440[0x3E4];
    f32 health;
    u8 pad828[8], emitter[0xC4];
    void *handler;
};
}

extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_00221668(s32);
Matrix *func_00275FF8(Body *);
void func_0020D1B0(void **, s32, s32, s128, s128, s128);
/* matching device: the call passes a position as well; the matched definition does not name it. */
s32 func_0020C62C(void *, s128, s128, f32, f32);
extern const s128 D_006CE1F0;
extern const Name D_006CE200, D_006CE220;
extern u8 D_006A6280[];
extern s8 D_00731FA0;
extern void *D_00731FA8;
void func_0016F6D4(const Name *, s128, f32);
void func_0017DA18(void *);
s32 func_001728F8(void *, s32);
}

static inline s32 maskedMatch(s128 input, s128 pattern)
{
    /* matching device: reduce the comparison in the key register. */
    register s128 key asm("t7") = pattern;
    m2c_ee_v2di mask;
    m2c_ee_v2di value = (m2c_ee_v2di)input;
    /* matching device: ignore the bytes after the end of the key. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(key));
    /* matching device: invert the mask with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    /* matching device: mask the source name in place. */
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    /* matching device: reduce the word comparison in the key register. */
    asm("pceqw %0,%1,%0" : "+r"(key) : "r"(value));
    s32 result;
    /* matching device: reduce the packed mask to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,%0,$0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(key));
    return result;
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline s128 sub(s128 a, s128 b)
{
    Vec va = (Vec)a;
    Vec vb = (Vec)b;
    vb = __builtin_mips5900_vsub(15, va, vb, vb);
    return (s128)vb;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

extern "C" s32 func_0016FC80(Actor *p, void *owner, Source *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (source && maskedMatch(source->name, D_006CE1F0))
        return 1;
    s128 incoming = hit->direction;
    s32 weak = 0;
    p->last = *hit;
    p->health -= p->last.amount;
    f32 facing = dot((Vec)p->body->direction, normalized((Vec)incoming));
    if (facing > 0.0f) {
        p->health -= p->settings->extra;
        weak = 1;
    }
    s128 position = p->body->position;
    Name name;
    if (weak)
        name = D_006CE200;
    else
        name = D_006CE220;
    func_0016F6D4(&name, position, 1.0f);

    if (p->health <= 0.0f) {
        s128 origin = p->position;
        s128 offset = sub(origin, func_00275FF8(p->body)->row[3]);
        s128 direction = p->body->direction;
        s128 point = func_00275FF8(p->body)->row[3];
        func_0020D1B0(&p->effect, 0, facing > 0.0f, point, direction, offset);
        if (!func_00221668((s32)source)) {
            void *effect = p->effect;
            if (effect) {
                s128 position = func_00275FF8(p->body)->row[3];
                func_0020C62C(effect, p->last.direction, position, 0.1f, 1.0f);
            }
        }
        if (facing >= 0.0f && !p->secondary) {
            if (!D_00731FA0) {
                D_00731FA0 = 1;
                D_00731FA8 = D_006A6280;
            }
            p->handler = &D_00731FA8;
            func_0017DA18(p->emitter);
            if (!func_00221668((s32)source)) {
                void *effect = p->secondary;
                if (effect) {
                    s128 position = func_00275FF8(p->body)->row[3];
                    func_0020C62C(effect, p->last.direction, position, 0.1f, 1.0f);
                }
            }
        }
    }
    func_001728F8(owner, p->health > 0.0f ? 4 : 5);
    return 1;
}
