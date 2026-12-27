/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef f32 Vec __attribute__((vector_size(16)));

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec v, f32 factor)
{
    return __builtin_mips5900_vmulf(15, v, factor, v);
}

static inline f32 first(s128 v)
{
    f32 x;
    /* matching device: extract the low lane without converting its bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 withY(s128 v, f32 y)
{
    s128 low;
    /* matching device: interleave the height with the first lane. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* Layouts inferred from the three segment tests and the motion update. */
struct Range {
    f32 from, to;
} __attribute__((aligned(16)));

union RangeBits { Range range; f32 part[2]; s128 q; };

struct Probe {
    s128 direction;
    Range range;
};

/* matching device: copy a range as one quadword through t7, also when its source changes before the store. */
static inline void copyRange(Range &out, const Range &in)
{
    register s128 bits asm("t7") = ((const RangeBits *)&in)->q;
    ((RangeBits *)&out)->q = bits;
}

struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};

struct Mover {
    u8 pad[0x20];
    s128 pos;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    s128 facing;
    u8 padF0[0x334 - 0xF0];
    s32 material;
    u8 pad338[0x790 - 0x338];
    Vec motion;

    void shift(Vec offset)
    {
        /* matching device: keep the original motion in a general register for the Y read. */
        register Vec old asm("t7") = motion;
        asm("" : "+r"(old));
        Vec step = scale(offset, 1.0f);
        /* matching device: reuse the vector register holding the scaled step. */
        register Vec sum asm("vf1") = add(old, step);
        asm("" : "+j"(sum));
        motion = (Vec)withY((s128)sum, first(m2c_ee_prot3w((s128)old)));
    }
};

extern "C" {
Hit LineHit_construct(Vec, Vec, void *, s32, u8);
void playerDebug_addLine(s32, u128, u128, u8);

s32 PlayerBody_leaveGap(Mover *self)
{
    s32 material = self->material;
    bool airborne = !(material & 1);
    if (airborne)
        return 0;

    /* Two probes along the facing direction with opposite ends, one across it. Each is filled in the scratch probe
     * and copied. */
    Probe probes[3], probe;
    /* matching device: mark the scratch endpoint as overwritten before filling the first probe. */
    asm("" : "=m"(probe.range.to));
    s128 facing = self->facing;
    s128 up = m2c_ee_pcpyud(0, 0);
    /* matching device: the endpoint stores wait for each other. */
    asm("" : "+m"(probe.range.to) : "m"(probe.range.from));
    f32 minusZ = -first(m2c_ee_pcpyud(facing, 0));
    probe.range.from = -2.0f;
    probe.range.to = 2.0f;
    copyRange(probes[0].range, probe.range);
    f32 x = first(facing);
    probe.range.to = -2.0f;
    Vec pos = (Vec)self->pos;
    probes[0].direction = facing;
    probe.range.from = 2.0f;
    s128 zPair = m2c_ee_ppacw_bits(0.0f, x);
    f32 y = self->height;
    s128 low;
    /* matching device: interleave the position and height before assembling the high lanes. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    /* matching device: hold the negated Z in a general register. */
    asm("" : "+r"(minusZ));
    /* matching device: the second direction is stored after the first range. */
    asm("" : "+r"(facing) : "m"(probes[0].range), "m"(probes[0].range));
    copyRange(probes[1].range, probe.range);
    s128 downBits;
    /* matching device: insert the half-unit drop in the second lane. */
    asm("pextlw %0,%1,%2" : "=r"(downBits) : "r"(-0.5f), "r"((s128)0));
    probe.direction = facing;
    probe.range.to = 2.0f;
    Vec down = (Vec)m2c_ee_pcpyld(up, downBits);
    Vec at = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)pos, (s128)pos), low);
    probe.range.from = -2.0f;
    /* matching device: a second use of the negated Z moves it to t1 before the pack that shares its cycle. */
    register f32 acrossX asm("t1") = minusZ;
    Vec point = add(at, down);
    asm("" : "+m"(probes[0].range) : "m"(probes[1].direction), "r"(acrossX));
    s128 xPair = m2c_ee_ppacw_bits(0.0f, minusZ);
    probes[1].direction = probe.direction;
    /* matching device: keep the last endpoint store ahead of the third probe. */
    asm("" : "+m"(probe.range.from));
    /* matching device: finish the second probe before the across vector is packed. */
    asm("" : "+r"(zPair) : "m"(probes[1].direction));
    s128 side = m2c_ee_ppacw(zPair, xPair);
    probe.direction = side;
    probes[2] = probe;
    s128 origin = (s128)point;
    for (s32 i = 0; i < 3; ++i) {
        const Probe &p = probes[i];
        Vec base = (Vec)origin;
        Vec from = scale((Vec)p.direction, p.range.from);
        Vec to = scale((Vec)p.direction, p.range.to);
        Hit hit = LineHit_construct(add(base, from), add(base, to), 0, 0, 0);
        Vec a = add(base, from), b = add(base, to);
        playerDebug_addLine(8, (u128)a, (u128)b, 0);
        if (hit.hit) {
            self->shift(from);
            break;
        }
    }
    return 1;
}
}
