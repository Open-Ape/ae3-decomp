/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane and the rotated basis. */
register Vec unit asm("vf0");

struct Matrix {
    s128 x, y, z, w;
};

/* The two control points and the timer lookup suggest these layouts. */
struct Entry {
    u8 pad[0x2C];
    void *transform;
    s128 position;
};
struct Track {
    u8 pad[0x180];
    Vec start;
    u8 pad190[0x60];
    Vec end;
    u8 pad200[0x60];
    Entry **first, **last;
    u8 pad268[0x10];
    f32 interval;
    u8 pad27C[0x24];
    Matrix matrix;

    u32 size() const { return last - first; }
};
struct VReleaseJumping {
    u8 pad[0x14];
    Track *track;
    u8 pad18[0x28];
    f32 time;
};

/* matching device: func_00468E24, func_0044BE04, func_004748AC and func_00359E74 use other 128-bit types here than in their own files. */
extern "C" {
extern Vec D_00745240;
u32 func_0060DFA0(Track *, f32);
void func_0060DFF0(Entry ***, u32);
void func_0060C088(Matrix *, void *);
Vec func_00468E24(Matrix *, s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044BE04(Vec);
f32 func_004748AC(s128, s128);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
    func_00441F40(&m);
    Vec w;
    /* matching device: the two masked moves define all four lanes. */
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec scale(Vec v, f32 k)
{
    return __builtin_mips5900_vmulf(15, v, k, v);
}

/* The quaternion that turns the unit vector a onto the unit vector b. */
static inline s128 between(s128 a, s128 b)
{
    f32 d = func_004748AC(a, b) + 1.0f;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
    f32 len = __builtin_sqrtf(d + d);
    return func_0044C3C8(raw(scale(cross, 1.0f / len)), len * 0.5f);
}

static inline f32 whole(f32 x)
{
    f32 r;
    /* matching device: truncate in the FPU, which C cannot express without a move to a general register. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline Entry *&at(Track *track, u32 i)
{
    func_0060DFF0(&track->first, i);
    return track->first[i];
}

extern "C" void VReleaseJumping_onPreDraw(VReleaseJumping *self)
{
    Matrix result, base, rotation, scratch;
    f32 time = self->time;
    Track *track = self->track;
    Matrix &out = track->matrix;
    u32 i = func_0060DFA0(track, time);
    u32 next = i + 1;
    Entry *entry = at(track, i);
    func_0060C088(&rotation, entry->transform);
    Vec a = func_00468E24(&rotation, func_0044C3C8(entry->position, 1.0f));
    Vec b;
    if (next < track->size()) {
        entry = at(track, next);
        func_0060C088(&rotation, entry->transform);
        b = func_00468E24(&rotation, func_0044C3C8(entry->position, 1.0f));
    } else {
        b = track->end;
    }
    f32 t = (time - whole(time / track->interval) * track->interval) / track->interval;
    Vec position = __builtin_mips5900_vadd(15, scale(a, 1.0f - t), scale(b, t), a);
    position = __builtin_mips5900_vadd(15, position, D_00745240, position);
    translate(base, rotation, (s128)position);

    s128 forward = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    Track *line = self->track;
    s128 direction = func_0044BE04(__builtin_mips5900_vsub(15, line->end, line->start, line->end));
    s128 q = between(forward, direction);
    func_00441F40(&scratch);
    rotation = *func_00359E74(&scratch, q);
    func_00441F40(&result);
    func_00441F70(&result, &base, &rotation);
    out = result;
}
