#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the segment queries and motion updates. */
struct State {
    u8 pad0[0x210];
    Vec pos, dir, delta;
    u8 pad240[0xC0];
    Vec normal;
    u8 pad310[0x30];
    Vec surface;
    u8 pad350[0x10];
    Vec target;
    u8 pad370[0x310];
    Vec input;
    u8 pad690[0x64];
    u32 flags;
    u8 pad6F8[0x40];
    f32 height;
    u8 pad73C[0x1C];
    u8 active;
#ifdef VERSION_SCPS_15096
    u8 pad759[0x13];
#else
    u8 pad759[0x1B];
#endif
    s32 filter;
};
struct Hit {
    Vec point, normal;
    u8 pad20[12], hit;
};
struct Buffer {
    u8 *data;
    s32 count;
    u8 pad8[8];
};

extern "C" {
void func_0028FFB0(Hit *, Vec, Vec, s32, f32, s32, s32);
void func_0029045C(Buffer *, Vec, s32, s32, s32, f32);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec addStep(Vec a, Vec b)
{
    /* matching device: hold the projected endpoint in vf2 before the argument copy. */
    register Vec v asm("vf2") = __builtin_mips5900_vadd(15, a, b, b);
    asm("" : "+j"(v));
    return v;
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 s)
{
    return __builtin_mips5900_vmulf(15, a, s, a);
}

static inline Vec unit(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return scale(v, inv);
}

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(Vec v)
{
    return getX((Vec)m2c_ee_pcpyud((s128)v, 0));
}

/* matching device: empty constructors retain the vector array loops. */
struct Point {
    Vec v;
    Point() {}
};
struct Edge { Point p[4]; };

extern "C" {
void func_002E6F7C(Edge *, Buffer *, Vec, Vec);
f32 func_004748AC(Vec, Vec);
}

static inline Vec setY(Vec v, f32 y)
{
    s128 xy;
    /* matching device: insert Y without changing X, Z or W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), xy);
}

static inline f32 getY(Vec v)
{
    return getX((Vec)m2c_ee_prot3w((s128)v));
}

static inline f32 length(Vec d)
{
    return __builtin_sqrtf(func_004748AC(d, d));
}

static inline void release(Buffer &b)
{
    if (b.data)
        delete[] b.data;
}

/* Layout inferred from the segment constructor and the two endpoint updates. */
struct Segment {
    u8 pad0[0x20];
    Vec start, end;
    u8 pad40[0x40];
};
extern "C" void func_0054240C(Segment *);
extern "C" s32 func_002BB814(Segment *, s32);

static inline Vec setZ(Vec v, f32 z)
{
    s128 hi = m2c_ee_pcpyud((s128)v, (s128)v);
    s128 pair;
    /* matching device: insert Z and retain W. */
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(z), "r"(hi));
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(pair), (s128)v);
}

static inline bool descending(Vec a, Vec b)
{
    return getZ(a) > getZ(b);
}

static inline f32 probeEdge(Edge &edge, Buffer &buffer, Hit *hit, f32 radius)
{
    edge.p[0].v = add(hit->point, hit->normal);
    edge.p[0].v = setW(edge.p[0].v, 1.0f);
    func_0029045C(&buffer, edge.p[0].v, 0, 4, 0, radius);
    func_002E6F7C(&edge, &buffer, hit->normal, edge.p[0].v);
    return length(sub(edge.p[0].v, edge.p[2].v));
}

extern "C" void func_002BBBDC(Segment *out, State *s)
{
    /* matching device: save the output pointer before packing the aim and clearing the counter. */
    asm("" : "+r"(out));
    s128 aim = m2c_ee_vec4_bits(0.0f, 1.2f, -3.0f, 0.0f);
    s32 attempt = 0;
    Edge edge;
    Hit center, side, offset;
    Buffer buffer;
    Segment segment;

    Vec v = (Vec)aim;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));

    Vec pos = s->pos;
    /* matching device: reuse the low zero word when packing the elevated start. */
    register f32 zero asm("t7") = 0.0f;
    s128 high = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: load the position between the wait and the direction multiply. */
    asm("" : "+r"(high) : "j"(pos));
    s128 low = m2c_ee_ppacw_bits(10.0f, zero);
    Vec up = (Vec)m2c_ee_ppacw(high, low);
    Vec direction = scale(v, inv);
    /* matching device: add in vf1 before copying the starting point to a saved register. */
    register Vec first asm("vf1");
    asm("vadd.xyzw %0,%1,%2" : "=j"(first) : "j"(pos), "j"(up));
    Vec start = first;
    Vec end = addStep(first, scale(direction, 60.0f));

    for (;;) {
        Hit *selected = 0;
        Hit *query = &center;
        /* matching device: clear the scalar argument ahead of the filter load. */
        register f32 radius asm("$f12") = 0.0f;
        func_0028FFB0(query, start, end, s->filter, radius, 4, 0);
        if (!center.hit) {
            f32 x = 8.0f;
            for (s32 i = 0; i < 2; ++i) {
                Vec shift = (Vec)m2c_ee_vec4_bits(x, 0, 0, 0);
                func_0028FFB0(&side, start, add(start, shift), s->filter, 0.0f, 4, 0);
                /* matching device: compute both shifted endpoints in vf2 and vf1 before testing the hit. */
                register Vec shiftedStart asm("vf2") = add(start, shift);
                register Vec shiftedEnd asm("vf1") = add(end, shift);
                /* matching device: copy the end first and pass the start in the branch delay slot. */
                asm("" : "+j"(shiftedStart) : "j"(shiftedEnd));
                if (side.hit) {
                    x -= 16.0f;
                    continue;
                }
                func_0028FFB0(&offset, shiftedStart, shiftedEnd, s->filter, 0.0f, 4, 0);
                if (offset.hit) {
                    if (probeEdge(edge, buffer, &offset, 2.0f) > 5.0f) {
                        selected = &offset;
                        release(buffer);
                        break;
                    }
                    release(buffer);
                }
                x -= 16.0f;
            }
        } else {
            selected = query;
        }
        if (!selected)
            break;
        if (probeEdge(edge, buffer, selected, 10.0f) < 5.0f) {
            release(buffer);
            break;
        }
        Vec target = (Vec)m2c_ee_vec4_bits(getX(s->pos), getY(edge.p[0].v) + 5.0f,
                                            getZ(selected->point), 1.0f);
        end = addStep(start, scale(unit(sub(target, start)), 60.0f));
        if (++attempt >= 17) {
            release(buffer);
            break;
        }
        release(buffer);
    }

    func_0054240C(&segment);
    segment.start = end;
    segment.end = start;
    if (func_002BB814(&segment, s->filter)) {
        out->end = segment.end;
        out->start = segment.start;
    } else {
        out->end = start;
        /* matching device: keep the original start in t6 for both smoothed coordinates. */
        register Vec prev asm("t6") = out->start;
        f32 y = getY(prev);
        f32 z = getZ(prev);
        end = setY(end, (getY(end) - y) * 0.1f + y);
        out->start = setZ(end, (getZ(end) - z) * 0.2f + z);
    }

    /* matching device: reload the two endpoints after either assignment path. */
    asm("" ::: "memory");
    Vec p = out->start;
    Vec q = out->end;
    if (descending(p, q))
        out->end = setZ(q, getZ(p) + 1.0f);
}
