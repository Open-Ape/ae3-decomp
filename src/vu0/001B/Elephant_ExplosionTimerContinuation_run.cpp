#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector scheduling. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Result { s16 index, id; };
struct Matrix { Vec x, y, z, pos; };
struct Point { Vec position, delta; };
/* Inferred from the twelve point updates and the 0x1E0 stride. */
struct Piece {
    Point points[12];
    s128 center;
    u8 pad190[0x50];
};
struct Model {
    u8 pad[0x40];
    Vec pos;
    u8 pad50[0x52];
    bool flagA2;
    u8 padA3;
    s32 state;
    u8 padA8[4];
    bool flagAC;
};
struct Param { u8 pad[0x254]; s32 id; };
struct Handler { const void *table; };

extern "C" {
extern f32 game_pictureTime;
void LoosePart_release(Piece *);
Vec randomDirectionInSpace();
void Matrix_construct(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
Vec simd_withW(Vec, f32);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
void SoftBall_setSpin(Point *, const Vec *);
void SoftBall_addVelocity(Point *, Vec);
const Name *enemy_getCenterMarkName();
s32 enemy_ActionMachine_dispatch(void *, s32);
Matrix *Puppet_getMatrix(Model *);
void effects_playWithMatrix(Result *, Name *, const Matrix *);
void Puppet_setCulling(Model *, s32);
void Puppet_show(Model *, s32);
void dropItems(Vec *, s32, s32, s32);
s32 cameras_shake(f32, f32, f32, f32);
}

static inline Vec horizontal(Vec v)
{
    Pair xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec normalized(Vec v)
{
    Vec d;
    /* matching device: keep a second vector for the length while scaling the original. */
    asm("qmtc2 %2,%0\n\tqmtc2 %2,%1" : "=j"(d), "=j"(v) : "r"(v));
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec upAxis(Vec v)
{
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

/* matching device: inline the loop body so its four matrices share the caller's frame. */
static inline __attribute__((always_inline)) void scatter(u8 *part, s32 offset, const Vec &origin)
{
    Piece *piece = (Piece *)(part + offset);

    LoosePart_release(piece);
    /* matching device: use the indexed byte offset for the center in s0 and load the origin second. */
    register s128 center asm("s0") = *(s128 *)(part + offset + 0x180);
    asm("" : "+r"(center) : : "memory");
    register Vec ref asm("vf1") = origin;
    asm("" : "+j"(ref), "+r"(center));
    /* matching device: subtract in vf2 and transfer the result in the call delay slot. */
    register Vec diff asm("vf2") = (Vec)center;
    asm("vsub.xyzw %0,%0,%1" : "+j"(diff) : "j"(ref));
    s128 delta = (s128)diff;
    Vec random = randomDirectionInSpace();
    /* matching device: add the random offset in vf3 after reloading the saved delta. */
    asm("" : "+r"(delta) : "r"(random));
    register Vec sum asm("vf3") = (Vec)delta;
    sum = __builtin_mips5900_vadd(15, sum, random, sum);
    asm("" : "+j"(sum));
    Vec flat = horizontal(sum);
    Vec dir = normalized(flat);
    /* matching device: hold the direction across the matrix calls in s4. */
    register s128 saved asm("s4") = (s128)dir;

    /* matching device: reuse vf3 for the up axis after packing the horizontal vector. */
    asm("" : "+r"(delta) : "r"(flat));
    register Vec up asm("vf3") = (Vec)delta;
    up = upAxis(up);
    asm("" : "+j"(up));
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(dir, up), up, dir);
    /* matching device: leave the direction live until the cross product is complete. */
    asm("" : "+r"(saved) : "j"(dir), "j"(axis));

    f32 angle = -game_pictureTime;
    Matrix basis, rotation, copy, temp;
    Matrix_construct(&rotation);
    angle *= 0.5f;
    Vec xyz = scale(axis, fastSin(angle));
    Vec q = simd_withW(xyz, fastCos(angle));
    Matrix_construct(&temp);
    copy = *Matrix_fromQuaternion(&temp, q);
    rotation = copy;
    basis = rotation;
    SoftBall_setSpin(piece->points, &basis.x);

    /* matching device: reload s4 into vf2 and scale into a separate register. */
    asm("" : "+r"(saved));
    register Vec out asm("vf2") = (Vec)saved;
    asm("" : "+j"(out));
    Vec speed = scale(out, game_pictureTime);
    asm("" : "+j"(speed) : "j"(out));
    SoftBall_addVelocity(piece->points, scale(speed, 50.0f));
    Vec vertical;
    /* matching device: reserve a vector for the masked writes to XZW and then Y. */
    asm("" : "=j"(vertical));
    vertical = __builtin_mips5900_vsub(13, unit, unit, vertical);
    vertical = __builtin_mips5900_vaddbc(2, unit, unit, 8, vertical);
    SoftBall_addVelocity(piece->points, scale(scale(vertical, game_pictureTime), 100.0f));
}

extern "C" {
extern const Name D_006D6420, D_006D6440, D_006D6460, D_00735420;
extern const u8 Elephant_VanishContinuation_vtable[], D_0063F570[];
extern s8 D_00735AE0;
extern Handler D_00735B50;
Matrix Puppet_markMatrixByName(Model *, const Name *);
s32 elephant_playSound(Name *, Vec, f32);
void gunpod_Machine_dispatch(void *, s32);
void Puppet_replaceTexture(Model *, Name *, Name *);
void Elephant_releaseRiders(void *);
s32 stage_isSnakeGame();
s32 playerCamera_findInterface();
void *playerCamera_find();
void Camera_removeRequest(void *, const void *);
}

/* Field names inferred from model, state and point updates. */
struct Actor {
    u8 pad0[0x10], part[0x20];
    Param *param;
    u8 pad34[4];
    Model *model;
    u8 pad3C[0x5F8];
    f32 time, duration;
    s32 state;
    u8 pad640[8];
    Handler *handler;
    u8 action[0x8B4], effect[0x18];
    Model *secondary;
    u8 padF1C[0xE4];
    Piece pieces[20];
    u8 pad3580[12];
    bool flag;
};

/* At each 0.2-second tick, plays the break sound and requests gun destruction, then scatters 20 pieces, drops items
 * and releases the riders on the final tick. */
extern "C" void Elephant_ExplosionTimerContinuation_run(void *, void *, Actor *self)
{
    Model *model = self->model;
    Matrix m = Puppet_markMatrixByName(model, enemy_getCenterMarkName());
    Vec pos = self->model->pos;
    Name first;
    Name *arg = &first;
    first = D_006D6420;
    elephant_playSound(arg, pos, 1.0f);
    gunpod_Machine_dispatch(self->effect, 2);
    if (!self->state) {
        if (!D_00735AE0) {
            D_00735B50.table = Elephant_VanishContinuation_vtable;
            D_00735AE0 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00735B50;
        enemy_ActionMachine_dispatch(self->action, 3);
        first = D_006D6440;
        Name second;
        Name *other = &second;
        second = D_006D6460;
        Puppet_replaceTexture(model, other, &first);
        Result result;
        Result *out = &result;
        Name name;
        Name *argName = &name;
        name = D_00735420;
        effects_playWithMatrix(out, argName, Puppet_getMatrix(model));
        Puppet_setCulling(model, 0);
        Puppet_show(self->secondary, 0);
        dropItems(&m.pos, 1, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 20; ++i)
            scatter((u8 *)self + i * sizeof(Piece), 0x1000, m.pos);
        Elephant_releaseRiders(self->part);
        if (!stage_isSnakeGame() && playerCamera_findInterface())
            Camera_removeRequest(playerCamera_find(), D_0063F570);
        cameras_shake(1.0f, 10.0f, 1.0f, 0.0f);
    }
}
