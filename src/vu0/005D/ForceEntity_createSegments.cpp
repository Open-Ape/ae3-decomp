/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "m2c_ee_packed.h"
#include "game/entity/ForceEntity.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Names are inferred from how this function samples the track and fills the segments. */
struct Frame { s128 pos; f32 x, y, z, w; s128 scale; };
struct Track {
    virtual void slot0() = 0;
    virtual void release() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Frame *, s32, f32) = 0;
};
struct Handle { Track *track; };
struct Segment {
    s128 center, forward, up, side;
    f32 length, unk44, width, height, time, step;
    s32 index;
    u8 pad5C[4];
    s128 axes[4];
    s128 unkA0;
};
struct Segments { void *start, *finish, *end; };

extern "C" {
void ForceSegment_construct(Segment *);
s128 simd_withW(s128, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
void vector_pushBack_ForceSegment(Segments *, Segment *const &);
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec sumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 invSqrt(Vec squared)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squared, 1));
}

static inline Vec Normal(Vec v)
{
    f32 inv = invSqrt(sumXYZ(__builtin_mips5900_vmul(15, v, v, v)));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

static inline f32 Length(Vec v)
{
    return __builtin_sqrtf(getX(sumXYZ(__builtin_mips5900_vmul(15, v, v, v))));
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* Cuts the path of a wind or current into boxes with centre, direction, length, width and height; called when the
 * object is made. */
extern "C" void ForceEntity_createSegments(ForceEntity *self)
{
    f32 last = 0.0f;
    Track *track = ((Handle *)self->path)->track;
    f32 time = last;
    f32 duration = track->duration();
    f32 step = self->settings.step;
    s32 count = 0;
    s128 prev = 0;

    for (; time < duration; time += step) {
        Frame frame;
        /* matching device: the union keeps an otherwise unused stack copy of the position. */
        union { Vec v; f32 f[4]; } saved;

        ((Handle *)self->path)->track->sample(&frame, 0x111, time);
        s128 pos = frame.pos;
        saved.v = (Vec)pos;
        if (count > 0) {
            Vec from = (Vec)prev;
            /* matching device: hold the position in vf2 and the squared length in vf4. */
            register Vec to asm("vf2") = (Vec)pos;
            register Vec dirv asm("vf4");
            Vec delta = __builtin_mips5900_vsub(15, to, from, to);
            /* matching device: keep both ends loaded while the difference is formed. */
            asm("" : "+j"(delta) : "j"(from));
            dirv = __builtin_mips5900_vmul(15, delta, delta, delta);
            /* matching device: form the middle point in vf2, in two separate steps. */
            asm("" : "+j"(to));
            to = Add(to, from);
            asm("" : "+j"(to));
            Vec mid = Scale(to, 0.5f);
            dirv = sumXYZ(dirv);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dirv, 1));
            dirv = __builtin_mips5900_vmulf(15, delta, inv, dirv);
            s128 dir = (s128)dirv;
            s128 up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f);
            /* matching device: the difference stays live, so the direction is built in vf4. */
            asm("" : "+j"(dirv) : "j"(delta));
            Vec side = Normal(Cross(dirv, (Vec)up));

            Segment *segment = (Segment *)operator new(sizeof(Segment));
            ForceSegment_construct(segment);
            segment->up = up;
            segment->time = (time + last) * 0.5f;
            segment->step = step;
            segment->index = count - 1;
            segment->side = (s128)side;
            f32 width = self->settings.width, height = self->settings.height;
            segment->width = width;
            segment->height = height;
            segment->center = (s128)mid;
            segment->forward = dir;
            segment->length = Length(Sub((Vec)pos, (Vec)prev));

            Segment *node = segment;
            s128 x = SetW((s128)side, 0.0f);
            s128 y = simd_withW(up, 0.0f);
            s128 z = simd_withW(segment->forward, 0.0f);
            s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
            segment->axes[0] = x;
            segment->axes[1] = y;
            segment->axes[2] = z;
            segment->axes[3] = w;
            vector_pushBack_ForceSegment((Segments *)&self->segments, node);
        }
        last = time;
        count++;
        prev = pos;
    }
}
