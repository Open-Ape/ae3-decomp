/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

/* matching device: the name is copied through a vector-typed member by its own constructor. */
struct Text { Vec lo, hi; };
struct Name {
    Text text;
    Name(const Name &o) { text = o.text; }
};
/* matching device: a one-member structure keeps the target store ahead of the next position load. */
struct Point { s128 v; };
struct Matrix { s128 x, y, z, pos; };

/* Layouts inferred from the gun joint, the target lookup and the three laser effects. */
struct Model { u8 pad[0x40]; s128 position; };
struct Table { const void *functions; };
struct Actor {
    u8 pad0[0x34];
    Model *model;
    u8 pad38[0x64C - 0x38];
    f32 delay, interval;
    s32 state;
    u8 pad658[8];
    Table *table;
    u8 task[0x6CC - 0x664];
    void *target;
    u8 pad6D0[0xBD0 - 0x6D0];
    u8 beam[0x28];
    bool firing;
    u8 padBF9[0x1950 - 0xBF9];
    s32 effects[3];
};

extern "C" {
extern s8 D_007350E8;
extern Table D_007351C0;
extern const u8 enemy_MonkeyUfo_LaserTimerContinuation_vtable[];
extern const Name D_006D52D0, D_006D52F0, D_006D5310, D_006D5330, D_006D5350;
s32 enemy_ActionMachine_dispatch(void *, s32);
Matrix Puppet_getNodeMatrixByName(Model *, const Name &);
/* matching device: the point is passed and returned as a whole quadword here. */
s128 entity_getNearestTargetPoint(void *, s128);
/* matching device: the point is passed and returned as a whole quadword here. */
s128 sufo_findLaserGroundWithin(const s128 *, f32);
void enemy_MonkeyUfoLaser_setEndpoints(void *, const s128 *, const s128 *);
void Matrix_construct(Matrix *);
s32 enemyEffect_playWithMatrix(s32 *, const Name &, const Matrix *, s32);
s32 sufo_playSound(const Name &, s128, f32);
}

static inline s128 rotateLanes(s128 a) { return (s128)__builtin_mips5900_prot3w((Words)a); }
static inline s128 upperHalves(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((Pair)a, (Pair)b); }

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    s128 zero = 0;
    s128 pos = upperHalves(zero, rotateLanes((s128)unit));
    s128 y = upperHalves(pos, zero);
    s128 x = rotateLanes(y);
    s128 z = rotateLanes(x);
    m.pos = pos;
    m.y = y;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

static inline s128 withW(s128 v, f32 w)
{
    Words zw;
    /* matching device: insert W next to the unchanged Z lane. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (s128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

/* Starts the laser: aims beside the target and attaches the three effects where the beam lands. */
extern "C" void enemy_MonkeyUfo_LaserAnimContinuation_run(void *, void *, Actor *self)
{
    if (!D_007350E8) {
        D_007351C0.functions = enemy_MonkeyUfo_LaserTimerContinuation_vtable;
        D_007350E8 = 1;
    }
    self->table = &D_007351C0;
    self->interval = 5.0f;
    self->delay = 5.0f;
    self->state = 1;
    enemy_ActionMachine_dispatch(self->task, 3);

    Matrix m = Puppet_getNodeMatrixByName(self->model, Name(D_006D52D0));
    s128 found = entity_getNearestTargetPoint(self->target, self->model->position);
    Point target;
    target.v = found;
    /* The two masked writes define all four lanes: (0, 1, 0, 0). */
    Vec axis;
    axis = __builtin_mips5900_vsub(13, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(2, unit, unit, 8, axis);
    Vec side = normalized(withY(cross(subtract((Vec)self->model->position, (Vec)found), axis), 0.0f));
    Vec moved = add((Vec)found, scale(side, 20.0f));
    s128 start = (s128)moved;
    target.v = sufo_findLaserGroundWithin(&start, 50.0f);
    enemy_MonkeyUfoLaser_setEndpoints(self->beam, &m.pos, &target.v);
    m = Identity();
    m.pos = withW(target.v, 1.0f);
    enemyEffect_playWithMatrix(&self->effects[0], Name(D_006D52F0), &m, 3);
    enemyEffect_playWithMatrix(&self->effects[1], Name(D_006D5310), &m, 1);
    enemyEffect_playWithMatrix(&self->effects[2], Name(D_006D5330), &m, 1);
    s128 position = self->model->position;
    sufo_playSound(Name(D_006D5350), position, 1.0f);
    self->firing = true;
}
