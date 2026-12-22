/* matching device: -mvu0-use-vf1-vf31 for the path and rotation calculations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Handle { u8 slot[4]; };
struct Particle { u8 pad[0x40]; s128 size; };
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 row[4];
    Matrix() { func_00441F40(this); }
};
/* Vector-style iterator over the link ids. */
struct Iter {
    s32 *at;
    Iter(s32 *p) : at(p) {}
    s32 &operator*() const { return *at; }
    Iter &operator++() { ++at; return *this; }
    s32 *const &base() const { return at; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
struct Self {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x18];
    u8 link[0x118];
    Name name;
    u8 pad190[0x80];
    Matrix world;
    u8 pad250[0x60];
    f32 time, angle, height;
    s128 last;
    f32 yaw;
    u8 started;
    s32 *first, *end;
    u8 pad2E0[12];
    s32 index, frame, state;
    u8 pad2F8[0x20];
    f32 lift, speed;
    u8 pad320[8];
    f32 moved;
    u8 active;
    Iter begin() { return first; }
    Iter finish() { return end; }
};

extern "C" {
extern void *D_00699A00;
extern char D_00717248[], D_00717260[];
/* matching device: declared as bool because the caller stores the flag without a compare; the definition returns s32. */
bool func_0037AB94(Name *);
void func_0035AB88(Name *, const char *);
Handle *func_00165578(Handle *, Name *, s128);
Particle *func_001652A8(Handle *);
void func_005CD880(Self *);
void func_005CD924(Self *);
f32 func_003843F8(void *, const char *);
void func_005CD530(Self *, Matrix *, f32);
s128 func_00468E24(Matrix *, s128);
s128 func_0044BE04(s128);
f32 func_003729CC(f32, f32);
void func_003794F8(s128, s128, f32);
s128 func_0037A948();
void func_00379150(s128, s128, s128);
f32 func_004748AC(s128, s128);
void func_005CD9B4(Self *);
s32 func_003723B0(void *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(s128);
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044C3DC(s128, s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline s128 point(s128 v)
{
    s128 zw;
    /* matching device: replace W and preserve XYZ. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w((Words)zw), (Pair)v);
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(f32 f, s128 v) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline f32 GetX(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetZ(s128 v)
{
    return GetX((s128)__builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0));
}

static inline s128 Turn(s128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    s128 v = Scale(s, axis);
    return func_0044C3C8(v, func_0036DBF4(half));
}

static inline s128 Euler(s128 a)
{
    s128 x = Turn(func_0044BD3C(1, 0, 0, 0), func_0044C39C(a) * 0.5f);
    s128 y = Turn(func_0044BD3C(0, 1, 0, 0), func_0044C3A8(a) * 0.5f);
    s128 z = Turn(func_0044BD3C(0, 0, 1, 0), func_0044C3B8(a) * 0.5f);
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    return *func_00359E74(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline f32 Mod(f32 v, f32 period)
{
    f32 n = v / period;
    /* matching device: truncate through the FPU conversion pair. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(n));
    return v - n * period;
}

static inline f32 Wrap(f32 a)
{
    if (a < 0.0f)
        return Mod(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return Mod(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline f32 Heading(s128 v) { return func_003729CC(GetX(v), GetZ(v)); }

/* The value is named before the new heading is computed. */
static inline void Advance(f32 &value, f32 step) { value += step; }

void func_005CCF30(Self *self)
{
    ++self->frame;
    {
        Name n = self->name;
        self->active = func_0037AB94(&n);
    }
    if (self->state != 3 && self->active && !(self->frame & 15)) {
        Name n;
        Handle h;
        func_0035AB88(&n, D_00717248);
        func_00165578(&h, &n, self->pos);
        func_001652A8(&h)->size = Pack(3, 3, 3, 1);
    }
    self->speed -= 0.13f;
    self->lift += self->speed;
    if (self->lift < 0.0f) {
        self->lift = 0.0f;
        self->speed *= -0.8f;
    }
    if (!self->started) {
        func_005CD880(self);
        self->started = 1;
    }
    func_005CD924(self);
    self->height = func_003843F8(D_00699A00, D_00717260) * func_0036DA14(self->angle);
    Matrix path;
    func_005CD530(self, &path, self->time);
    path.row[3] = point(Add(func_00468E24(&path, (s128)unit), Scale(self->height, func_0044BE04(path.row[3]))));
    f32 heading = Heading(Sub(path.row[3], self->last));
    Matrix basis = path;
    basis.row[3] = Pack(0, 0, 0, 0);
    f32 bearing = Heading(func_00468E24(&basis, Pack(0, 0, 1, 1)));
    /* The rate constant is one step below 0.1f. */
    Advance(self->yaw, (Wrap(heading - bearing) - self->yaw) * 0.099999994f);
    self->world = path * Rotate(Euler(Pack(0, -self->yaw, 0, 0)));
    s128 origin = func_00468E24(&self->world, (s128)unit);
    func_003794F8(origin, Pack(0, 1, 0, 1), 30.0f);
    func_00379150(origin, func_0037A948(), Pack(1, 0, 0, 1));
    s128 now = func_00468E24(&self->world, (s128)unit);
    s128 delta = Sub(now, self->last);
    self->moved = __builtin_sqrtf(func_004748AC(delta, delta));
    self->last = now;
    func_005CD9B4(self);
    s32 id = func_003723B0(self->link);
    if (id) {
        s32 i = 0;
        for (Iter it = self->begin(); it != self->finish(); ++it, ++i) {
            if (*it == id) {
                self->index = i;
                break;
            }
        }
    }
}
}
