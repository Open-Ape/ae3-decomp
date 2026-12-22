/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }

private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Three rotation rows and a position. */
struct Frame {
    Vec4 x, y, z, w;
};

struct Target {
    struct Table {
        void *slot[3];
        s32 (*bone)(Target *, u128, Matrix *);
    } *table;
};

struct Box {
    u8 pad[0x60];
    Frame frame;
    Vec4 size;
    s32 round;
};

struct Pieces {
    const char *box[3], *round[3];
};

struct Throw {
    s32 mode, count;
    const char *const *names;
    f32 speed;
    Matrix frame;
    Throw(s32 mode, s32 count, const char *const *names, f32 speed, const Matrix &frame)
        : mode(mode), count(count), names(names), speed(speed), frame(frame) {}
};

struct Name {
    u128 lo, hi;
};

struct Handle {
    u16 id, generation;
};

extern "C" {
extern const u128 D_0071C780;
extern const Pieces D_0071C7E0;
extern const char D_0071C7F8[];
Target *func_00221644() throw();
void func_00441F70(Matrix *, const void *, const Matrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
void func_002215E0(const Throw *, u128, u128) throw();
void func_0035AB88(Name *, const char *) throw();
void func_00165518(Handle *, const Name *, u128, u128) throw();
void func_0020AF68(Box *) throw();
}

static inline Vec4 Make(f32 x, f32 y, f32 z, f32 w)
{
    return Vec4(func_0044BD3C(x, y, z, w));
}

/* A scale matrix: the diagonal of the size and w = 1. */
static inline Matrix Scale(Vec4 size)
{
    Matrix m;
    v4sf s = (v4sf)size.q;
    m.x = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (u128)unit;
    return Matrix(m);
}

static inline Matrix operator*(const Frame &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Vec4 normalized(const Vec4 &a)
{
    v4sf v = (v4sf)a.q;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    v4sf o;
    o = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), o);
    return Vec4((u128)o);
}

/* Breaks the box: throws its eight parts away from the hand, plays the effect and removes the box. */
extern "C" s32 func_0060FCA0(Box *self)
{
    Matrix hand;
    Target *target = func_00221644();
    target->table->bone(target, D_0071C780, &hand);
    Vec4 center = self->frame.w;
    center = center + Make(0.0f, self->size.y() * 5.0f, 0.0f, 0.0f);
    Matrix frame = self->frame * Scale(self->size);
    Vec4 from = center * 0.3f + Vec4(hand.w) * 0.7f;
    Vec4 aim = normalized(center - from);
    Pieces pieces = D_0071C7E0;
    Throw params(self->round, 8, self->round ? pieces.round : pieces.box, 10.0f, frame);
    func_002215E0(&params, from.q, aim.q);
    Handle handle;
    Name name;
    func_0035AB88(&name, D_0071C7F8);
    func_00165518(&handle, &name, self->frame.w.q, self->size.q);
    func_0020AF68(self);
    return 1;
}
