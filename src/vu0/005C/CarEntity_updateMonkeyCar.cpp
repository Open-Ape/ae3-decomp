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
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 row[4];
    Matrix() { Matrix_construct(this); }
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
bool isTriggerOn(Name *);
void Octaword_fromText(Name *, const char *);
Handle *effects_playAt(Handle *, Name *, s128);
Particle *EffectHandle_placement(Handle *);
void CarEntity_collectRanges(Self *);
void CarEntity_findPlayerRange(Self *);
f32 TrapConfig_getNumber(void *, const char *);
void CarEntity_getPathMatrix(Self *, Matrix *, f32);
s128 multiplyMatrixVector(Matrix *, s128);
s128 simd_normalize(s128);
f32 car_angleOfXZ(f32, f32);
void drawDebugSphere(s128, s128, f32);
s128 getPlayerPosition();
void drawDebugLine(s128, s128, s128);
f32 Vector_dot(s128, s128);
void CarEntity_updateMonkeyCarPhase(Self *);
s32 CarInterface_getFirstTouched(void *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(s128);
f32 simd_getY(s128);
f32 simd_getZ(s128);
s128 simd_withW(s128, f32);
s128 simd_multiplyQuaternions(s128, s128);
f32 fastSin(f32);
f32 fastCos(f32);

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
    f32 s = fastSin(half);
    s128 v = Scale(s, axis);
    return simd_withW(v, fastCos(half));
}

static inline s128 Euler(s128 a)
{
    s128 x = Turn(simd_Vector_make(1, 0, 0, 0), simd_getX(a) * 0.5f);
    s128 y = Turn(simd_Vector_make(0, 1, 0, 0), simd_getY(a) * 0.5f);
    s128 z = Turn(simd_Vector_make(0, 0, 1, 0), simd_getZ(a) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    return *Matrix_fromQuaternion(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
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

static inline f32 Heading(s128 v) { return car_angleOfXZ(GetX(v), GetZ(v)); }

/* The value is named before the new heading is computed. */
static inline void Advance(f32 &value, f32 step) { value += step; }

/* Moves the monkey car for one frame: jump, path with sway, phases, present section; probably unused in the finished
 * game, whose scripts make a SaruCar2 for a monkey car. */
void CarEntity_updateMonkeyCar(Self *self)
{
    ++self->frame;
    {
        Name n = self->name;
        self->active = isTriggerOn(&n);
    }
    if (self->state != 3 && self->active && !(self->frame & 15)) {
        Name n;
        Handle h;
        Octaword_fromText(&n, D_00717248);
        effects_playAt(&h, &n, self->pos);
        EffectHandle_placement(&h)->size = Pack(3, 3, 3, 1);
    }
    self->speed -= 0.13f;
    self->lift += self->speed;
    if (self->lift < 0.0f) {
        self->lift = 0.0f;
        self->speed *= -0.8f;
    }
    if (!self->started) {
        CarEntity_collectRanges(self);
        self->started = 1;
    }
    CarEntity_findPlayerRange(self);
    self->height = TrapConfig_getNumber(D_00699A00, D_00717260) * fastSin(self->angle);
    Matrix path;
    CarEntity_getPathMatrix(self, &path, self->time);
    path.row[3] = point(Add(multiplyMatrixVector(&path, (s128)unit), Scale(self->height, simd_normalize(path.row[3]))));
    f32 heading = Heading(Sub(path.row[3], self->last));
    Matrix basis = path;
    basis.row[3] = Pack(0, 0, 0, 0);
    f32 bearing = Heading(multiplyMatrixVector(&basis, Pack(0, 0, 1, 1)));
    /* The rate constant is one step below 0.1f. */
    Advance(self->yaw, (Wrap(heading - bearing) - self->yaw) * 0.099999994f);
    self->world = path * Rotate(Euler(Pack(0, -self->yaw, 0, 0)));
    s128 origin = multiplyMatrixVector(&self->world, (s128)unit);
    drawDebugSphere(origin, Pack(0, 1, 0, 1), 30.0f);
    drawDebugLine(origin, getPlayerPosition(), Pack(1, 0, 0, 1));
    s128 now = multiplyMatrixVector(&self->world, (s128)unit);
    s128 delta = Sub(now, self->last);
    self->moved = __builtin_sqrtf(Vector_dot(delta, delta));
    self->last = now;
    CarEntity_updateMonkeyCarPhase(self);
    s32 id = CarInterface_getFirstTouched(self->link);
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
