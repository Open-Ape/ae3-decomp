// Per-frame update of one analogue stick: the direction in camera space, and the state of the last held direction.
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31, -fno-sched-interblock and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, pos; };

// Raw controller state, one per port.
struct Pad {
    u8 pad[8];
    f32 leftX, leftY;
    f32 rightX, rightY;
};

struct Player {
    s32 port;
    u8 pad[0xEC];
};

struct Stick {
    s32 player;         // 0x00
    s32 side;           // 0x04 0 left, 1 right
    bool pushed;        // 0x08
    bool wasPushed;     // 0x09
    bool flagA;         // 0x0A
    s128 direction;     // 0x10
    s128 lastDirection; // 0x20
    s128 world;         // 0x30
    s128 held;          // 0x40
    f32 length;         // 0x50
    bool turned;        // 0x54
    bool settled;       // 0x55
    s32 turns;          // 0x58
    s32 clockwise;      // 0x5C
    f32 timer;          // 0x60
    bool changed;       // 0x64
    s32 changes;        // 0x68
};

extern "C" {
extern Player D_00649730[];
extern Pad D_006496F8[];
extern void *D_0064943C;
extern f32 D_00635488; // time step
const Matrix *func_002540C0(void *);
void func_00441F40(Matrix *);                          // identity
Matrix *func_00359F44(Matrix *, const Matrix *);       // inverse
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getZ(Vec v) { return getX((Vec)m2c_ee_pcpyud((s128)v, 0)); }
static inline f32 getY(Vec v) { return getX((Vec)m2c_ee_prot3w((s128)v)); }

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b) { return getX(products(a, b)); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the new Y above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix temp;
    func_00441F40(&temp);
    return *func_00359F44(&temp, &m);
}

extern "C" void func_0026F3DC(Stick *self)
{
    self->lastDirection = self->direction;
    Pad *pad = &D_006496F8[D_00649730[self->player].port];
    s128 packed;
    if (self->side == 0)
        packed = pack(pad->leftX, 0.0f, pad->leftY, 0.0f);
    else
        packed = pack(pad->rightX, 0.0f, pad->rightY, 0.0f);
    Vec v = (Vec)packed;
    self->direction = raw(normalize(v));
    f32 length = __builtin_sqrtf(dot(v, v));
    self->length = length;
    if (length == 0.0f) {
        self->flagA = false;
        self->world = 0;
    } else {
        const Matrix *camera = func_002540C0(D_0064943C);
        Matrix local = inverse(*camera);
        Vec right = scale(normalize((Vec)setY(local.x, 0.0f)), getX((Vec)self->direction));
        Vec forward = scale(normalize((Vec)setY(local.z, 0.0f)), getZ((Vec)self->direction));
        self->world = raw(sub(right, forward));
    }
    self->wasPushed = self->pushed;
    self->pushed = self->length >= 0.5f;
}

extern "C" void func_0026F5DC(Stick *self)
{
    Pad *pad = &D_006496F8[D_00649730[self->player].port];
    s128 packed;
    if (self->side == 1)
        packed = pack(pad->rightX, 0.0f, pad->rightY, 0.0f);
    else
        packed = pack(pad->leftX, 0.0f, pad->leftY, 0.0f);
    Vec v = (Vec)packed;
    s128 direction = raw(normalize(v));
    f32 length = __builtin_sqrtf(dot(v, v));
    self->turned = false;
    self->changed = false;
    Vec held = (Vec)self->held;
    f32 heldLength = __builtin_sqrtf(dot(held, held));
    if (length > 0.0f) {
        if (heldLength == 0.0f || dot(held, (Vec)direction) < 0.0f) {
            self->clockwise = getY(cross(held, (Vec)direction)) < 0.0f;
            self->held = direction;
            self->timer = 0.5f;
            if (heldLength > 0.0f)
                self->turned = true;
            self->changed = true;
        }
    } else if (heldLength > 0.0f) {
        self->held = pack(0.0f, 0.0f, 0.0f, 0.0f);
        self->changed = true;
    }
    if (self->changed)
        self->changes++;
    if (self->turned) {
        self->turns++;
        self->settled = false;
    } else {
        self->timer -= D_00635488;
        if (self->timer <= 0.0f) {
            self->timer = 0.0f;
            self->settled = true;
            self->turns = 0;
            self->changes = 0;
        }
    }
}
