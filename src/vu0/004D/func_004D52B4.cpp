#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: use the VU0 unit vector for projection. */
register Vec unit asm("vf0");

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Row;
struct Lane {
    Row *const row;
    const s32 index;
    Lane(Row *r, s32 i) : row(r), index(i) {}
    operator f32() const;
};

struct Row {
    union { s128 q; Vec v; };
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 v;
    /* matching device: keep the three latency slots before the packed shift. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(v) : "r"(index * 4), "r"(row->q));
    return low(v);
}

struct Matrix {
    Row r[4];

    Matrix(const Matrix &m) { *this = m; }

    Matrix &operator=(const Matrix &m)
    {
        r[0].v = m.r[0].v;
        r[1].v = m.r[1].v;
        r[2].v = m.r[2].v;
        r[3].v = m.r[3].v;
        return *this;
    }

    Matrix();
    Matrix(Words, Words, Words, Words);
};

struct CamMtx { f32 m[4][4]; } __attribute__((aligned(16)));
struct Mtx { f32 m[4][4]; } __attribute__((aligned(16)));
static inline const Matrix &asMatrix(const Mtx &m) { return *(const Matrix *)&m; }

/* Inferred from the camera calls and sprite draw parameters. */
struct Camera;
struct Context;
struct Renderer { u8 pad[0x28]; Context *context; };
struct View { s32 pad, id; };
struct Marker {
    Vec point;
    s32 timer, kind;
    f32 offsetX, offsetY, fade;
};

extern "C" {
extern Renderer *D_00649434;
extern View *D_0064943C;
extern s32 D_00649DC4;
s32 func_002A1988();
s32 func_00292DDC();
s32 func_003B7708(Context *, s32);
Camera *func_003B7738(Context *);
const CamMtx *func_003BAF48(Camera *);
const CamMtx *func_003BAF58(Camera *);
const CamMtx *func_003BAF68(Camera *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_0036DA14(f32);
void func_004D5BD8(Marker *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
void func_004D5DBC(Marker *, f32, f32, f32, f32, f32, f32, f32, f32, s32);
}

static inline void multiply(Matrix &out, const Matrix *a, const Matrix *b)
{
    func_00441F40(&out);
    func_00441F70(&out, a, b);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(low((s128)d));
}

static inline s128 project(Matrix m, Vec point)
{
    /* matching device: insert the homogeneous coordinate in the high word. */
    s128 pair = m2c_ee_ppacw_bits(1.0f, (s128)point);
    Vec p = (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(pair), (s128)point);
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.r[0].q, p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[1].q, p, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[2].q, p, 4, a);
    Vec v = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[3].q, p, 8, a);
    v = __builtin_mips5900_vaddbc(15, v, unit, 1, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, v, 8));
    return (s128)__builtin_mips5900_vmulf(7, v, inv, v);
}

extern "C" void func_004D52B4(Marker *self)
{
    if (func_002A1988() || func_00292DDC())
        return;
    /* matching device: keep zero in f25 across the matrix calls and lane packs. */
    register f32 zero asm("$f25") = 0.0f;
    Context *ctx = D_00649434->context;
    func_003B7708(ctx, D_0064943C->id);
    Camera *cam = func_003B7738(ctx);
    const CamMtx *a = func_003BAF48(cam);
    const CamMtx *b = func_003BAF58(cam);
    const CamMtx *c = func_003BAF68(cam);
    if (!cam || !b || !a || !c)
        return;

    Matrix screen, axes;
    /* matching device: keep the camera snapshots separate from the aligned matrix operands. */
    Mtx A;
    CamMtx aCopy = *a;
    __builtin_memcpy(&A, &aCopy, sizeof(A));
    Mtx B;
    CamMtx bCopy = *b;
    __builtin_memcpy(&B, &bCopy, sizeof(B));
    Mtx C;
    CamMtx cCopy = *c;
    __builtin_memcpy(&C, &cCopy, sizeof(C));

    /* matching device: share the packed zero pair between the identity and the lift. */
    f32 one = 1.0f;
    s128 zz = m2c_ee_ppacw_bits(zero, zero);
    s128 yAxis = m2c_ee_ppacw_bits(one, zero);
    s128 xAxis = m2c_ee_ppacw_bits(zero, one);
    Matrix identity((Words)m2c_ee_ppacw(zz, xAxis), (Words)m2c_ee_ppacw(zz, yAxis),
                    (Words)m2c_ee_ppacw(xAxis, zz), (Words)m2c_ee_ppacw(yAxis, zz));
    Matrix basis = identity * asMatrix(B) * asMatrix(A);
    /* matching device: copy the basis as a block before reusing it for projection. */
    __builtin_memcpy(&axes, &basis, sizeof(axes));
    multiply(basis, &asMatrix(C), &asMatrix(B));
    Matrix product = basis * asMatrix(A);
    screen = product;

    f32 t = 1.0f - self->timer / 64.0f;
    f32 lift = 1.0f - t;
    lift *= lift;
    lift *= lift;
    lift = 1.0f - lift * lift;

    /* matching device: read each axis in row order before packing the three coordinates. */
    f32 rx = axes.r[0][0];
    f32 ry = axes.r[1][0];
    f32 rz = axes.r[2][0];
    Vec right = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, rz), m2c_ee_ppacw_bits(ry, rx));

    f32 ux = axes.r[0][1];
    f32 uy = axes.r[1][1];
    f32 uz = axes.r[2][1];
    Vec up = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, uz), m2c_ee_ppacw_bits(uy, ux));
    f32 sx = length(right);
    f32 sy = length(up);

    Vec offset = (Vec)m2c_ee_ppacw(zz, m2c_ee_ppacw_bits(lift * 7.5f, zero));
    Vec point = __builtin_mips5900_vadd(15, self->point, offset, self->point);
    s128 p = project(screen, point);
    f32 x = low(p) - 1792.0f;
    f32 y = low(m2c_ee_prot3w(p)) - (2048 - D_00649DC4 / 2);
    f32 depth = low(m2c_ee_prot3w(m2c_ee_pcpyud(p, 0)));
    if (depth <= 4.0f)
        return;

    f32 inv = 1.0f / depth;
    f32 width = inv * sx * 1024.0f;
    f32 height = inv * sy * 1024.0f;
    f32 spacing = height;
    if (t < 0.25f) {
        lift = t * 4.0f;
        lift += func_0036DA14(lift * 3.1415927f) * 0.5f;
        width *= lift;
        height *= lift;
    } else if (t > 0.9f) {
        lift = (t - 0.9f) * 10.0f;
        lift *= lift;
        width *= lift * 3.0f + 1.0f;
        height *= 1.0f - func_0036DA14(lift * 1.5707964f);
    }

    if (x + width < -128.0f || x - width > 640.0f ||
        y + height < -128.0f || y - height > 576.0f)
        return;

    f32 alpha, intensity;
    if (self->timer == 55 || self->timer == 56) {
        intensity = 2.0f;
        alpha = 1.0f;
    } else if (self->timer == 54) {
        alpha = 0.0f;
        intensity = 1.0f;
    } else if (t > 0.9f) {
        intensity = (1.0f - t) * 10.0f;
        alpha = 1.0f;
    } else {
        alpha = intensity = 1.0f;
    }

    if (t < 0.4f) {
        self->offsetX = 0;
        self->offsetY = 0;
        self->fade = 1.0f;
    } else {
        f32 v = t - 0.4f;
        v *= v;
        self->offsetX = (-300.0f - x) * v;
        self->offsetY = (-300.0f - y) * v;
        self->fade = 1.0f - v;
    }

    switch (self->kind) {
    case 1:
        func_004D5BD8(self, x, y, -spacing * 0.25f, 0, width, height, alpha, intensity, 1, 1);
        func_004D5BD8(self, x, y, spacing * 0.25f, 0, width, height, alpha, intensity, 5, 0);
        break;
    case 2: {
        /* matching device: stage the two final float arguments before the position and size. */
        register f32 opacity asm("$f18") = alpha;
        register f32 strength asm("$f19") = intensity;
        func_004D5BD8(self, x, y, -spacing * 0.5f, 0, width, height, opacity, strength, 1, 1);
        func_004D5BD8(self, x, y, 0, 0, width, height, alpha, intensity, 1, 0);
        func_004D5BD8(self, x, y, spacing * 0.5f, 0, width, height, alpha, intensity, 0, 0);
        break;
    }
    case 3:
        return;
    case 4:
        func_004D5DBC(self, x, y, spacing * 0.25f + self->offsetX, self->offsetY, width * 3.0f,
                      height, alpha, self->fade, 1);
        break;
    case 5:
        func_004D5DBC(self, x, y, spacing * 0.25f + self->offsetX, self->offsetY, width * 4.0f,
                      height, alpha, self->fade, 0);
        break;
    }
}
