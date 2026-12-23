/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 row[4]; };
struct Joint;
/* A point of the track: a joint and an offset in its space. */
struct Node {
    u8 pad0[0x2C];
    Joint *joint;
    s128 offset;
};
/* std::vector<Node *> without its allocator. */
struct NodeList {
    Node **begin, **end, **limit;
    u32 size() const { return end - begin; }
    Node *&operator[](u32 i) { return *(begin + i); }
};
/* Names are inferred: a track runs from origin to end, with a node at every interval. */
struct Track {
    u8 pad0[0x180];
    s128 origin;
    u8 pad190[0x1F0 - 0x190];
    s128 end;
    u8 pad200[0x260 - 0x200];
    NodeList nodes;
    u8 pad26C[0x278 - 0x26C];
    f32 interval;
    u8 pad27C[0x2A0 - 0x27C];
    Matrix matrix;
};
struct VBindingState {
    u8 pad0[0x14];
    Track *track;
    u8 pad18[0x50 - 0x18];
    s128 position;
    u8 pad60[0x70 - 0x60];
    f32 distance;
};

extern "C" {
f32 func_004748AC(s128, s128);
s128 func_0044BE04(s128);
s128 func_0044C3C8(s128, f32);
void func_00441F40(Matrix *);
/* matching device: the vector arguments of the math helpers are declared as quadwords, which keeps them in general registers. */
Matrix *func_00359E74(Matrix *, s128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_00468E24(Matrix *, s128);
Matrix func_0060C088(Joint *);
u32 func_0060DFA0(Track *, f32);
void func_0060DFF0(NodeList *, u32);
}


static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 dot = func_004748AC(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(dot + dot);
    Vec axis = Scale(Cross((Vec)from, (Vec)to), 1.0f / s);
    return func_0044C3C8((s128)axis, s * 0.5f);
}

static inline Matrix &Translation(s128 t, Matrix &m)
{
    func_00441F40(&m);
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 zero = 0;
    s128 last = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(last, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (s128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return m;
}
static inline Matrix RotationMatrix(s128 rotation)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, rotation);
}


static inline f32 Remainder(f32 x, f32 y)
{
    f32 q = x / y;
    /* matching device: the quotient is truncated inside the FPU. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return x - q * y;
}

extern "C" void VBindingState_onPreDraw(VBindingState *self)
{
    Matrix result, place;
    {
        Track *line = self->track;
        f32 length = self->distance;
        Vec heading = (Vec)func_0044BE04(raw(Sub((Vec)line->end, (Vec)line->origin)));
        self->position = raw(Add((Vec)line->origin, Scale(heading, length)));
    }
    f32 distance = self->distance;
    Track *track = self->track;
    Matrix &out = track->matrix;
    u32 i = func_0060DFA0(track, distance);
    u32 next = i + 1;
    s128 from, to;
    {
        func_0060DFF0(&track->nodes, i);
        Node *node = track->nodes[i];
        Matrix m = func_0060C088(node->joint);
        from = func_00468E24(&m, func_0044C3C8(node->offset, 1.0f));
    }
    if (next < (u32)(track->nodes.end - track->nodes.begin)) {
        func_0060DFF0(&track->nodes, next);
        Node *node = track->nodes[next];
        Matrix m = func_0060C088(node->joint);
        to = func_00468E24(&m, func_0044C3C8(node->offset, 1.0f));
    } else
        to = track->end;
    f32 t = Remainder(distance, track->interval) / track->interval;
    s128 point = raw(Add(Scale((Vec)from, 1.0f - t), Scale((Vec)to, t)));
    {
        Matrix scratch;
        place = Translation(point, scratch);
    }
    s128 forward = packLowFirst(0.0f, 0.0f, 1.0f, 1.0f);
    s128 ahead = func_0044BE04(raw(Sub((Vec)self->track->end, (Vec)self->track->origin)));
    {
        Matrix turn = RotationMatrix(Rotation(forward, ahead));
        func_00441F40(&result);
        func_00441F70(&result, &place, &turn);
    }
    out = result;
}
