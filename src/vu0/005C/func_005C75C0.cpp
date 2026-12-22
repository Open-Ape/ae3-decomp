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
struct Source { u8 pad[0x10]; Name name; Vec position; };
struct Matrix { Vec row[4]; };
struct Actor {
    u8 pad[0x30];
    Vec position;
    u8 gap40[0xE0];
    u8 flag120, gap121[7], flag128;
    u8 gap129[0x97];
    u8 unrestricted;
    u8 gap1C1[0x7F];
    bool playerOnly, checkName;
    u8 gap242[0x2A];
    void *model;
    u8 gap270[0x49];
    u8 changed;
    u8 gap2BA[0x19A];
    f32 time;
    u8 pending;
    u8 gap459[0x17], event[0x10];
    u8 side;
    u8 gap481[0xB];
    u8 blocked;
    History hits;
};
}

extern "C" {
/* matching device: the matched definition takes the history as an integer address. */
s32 func_0044BE58(History *, Hit *);
Source *func_00221644();
/* matching device: the matched definition returns its output pointer and takes the last argument as a bool. */
void func_0026B5B4(Matrix *, void *, s32);
f32 func_0037A6E4(const f32 *);
void func_0037A6DC(f32 *, f32);
s32 func_00221668(s32);
s32 func_002216C0(Source *);
/* matching device: the 32-byte name is passed as an explicit return buffer. */
void func_0035AB88(Name *, const char *);
/* matching device: the matched definition returns a pointer, which is unused here. */
void func_00375E28(void *, const Name *);
const Name *func_003A5AB8();
const Name *func_003A5AC4();
Source *func_0032D214();
extern s32 D_0064991C;
extern const char D_00716BC0[];
}

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce four equal words to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool sameName(const Source &source, const Name &b)
{
    return equal(source.name.lo, b.lo) && equal(source.name.hi, b.hi);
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

static inline Vec horizontal(Vec value)
{
    s128 v = (s128)value;
    s128 xy;
    /* matching device: replace Y with the low word of the zero scalar. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec transform(const Matrix &m, const s128 &v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.row[0], (Vec)v, 1, m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[1], (Vec)v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[2], (Vec)v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m.row[3], (Vec)v, 8, a);
}

static inline bool locked(Actor *p)
{
    if (p->flag128 == 1 && p->flag120 == 1)
        return true;
    return false;
}

static inline s32 mode(Actor *p)
{
    return p->unrestricted ? 1 : p->playerOnly ? 2 : 0;
}

extern "C" s32 func_005C75C0(Actor *p, Source *from, s32 part, Hit *hit)
{
    /* matching device: the hit is allocated s2 before the source. */
    register Source *source asm("s3") = from;

    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (p->playerOnly && source != func_00221644())
        return 0;
    if (p->blocked)
        return 2;
    if (locked(p))
        return 0;

    Matrix matrix;
    Name event;
    f32 reset;
    Name *sent;
    if (mode(p) != 1) {
        func_0026B5B4(&matrix, p->model, 0);
        /* matching device: pack the offset from scalar float bits. */
        s128 offset = m2c_ee_vec4_bits(0.0f, 0.0f, 10.0f, 1.0f);
        Vec point = transform(matrix, offset);
        Vec pos = p->position;
        Vec forward = normalized(horizontal(__builtin_mips5900_vsub(15, point, pos, point)));
        Vec toward = normalized(__builtin_mips5900_vsub(15, source->position, pos, source->position));
        if (dot(forward, toward) < 0.0f)
            return 0;
        if (dot(forward, (Vec)hit->direction) > 0.0f)
            return 0;
    }
    if (func_0037A6E4(&p->time) > 0.5f) {
        func_0037A6DC(&reset, 0.0f);
        p->time = reset;
        if (p->playerOnly) {
            if (func_00221668((s32)source)) {
                if (D_0064991C != 5)
                    return 0;
                /* matching device: the event address is formed before the damage test on this path. */
                sent = &event;
                if (!(hit->amount >= 0.0f))
                    return 0;
                goto send;
            } else {
                return 0;
            }
        } else if (p->checkName) {
            if (!sameName(*source, *func_003A5AB8()) && !sameName(*source, *func_003A5AC4()))
                return 2;
        } else {
            if (func_002216C0(source))
                goto accepted;
            if (!func_00221668((s32)source) && source != func_0032D214())
                return 0;
        }
        sent = &event;
    send:
        func_0035AB88(sent, D_00716BC0);
        func_00375E28(p->event, sent);
    accepted:
        p->changed = 1;
        p->pending = 0;
        p->side = p->side != 1;
        return 1;
    }
    if (!p->pending) {
        p->pending = 1;
        return 2;
    }
    return 0;
}
