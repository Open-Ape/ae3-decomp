/* matching device: -mno-check-zero-division omits the trap on the constant divisor. */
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
    /* matching device: keep the input in a vector register for the length calculation
     * and transfer a second copy for the final scale. */
    Vec direction;
    asm("qmtc2 %1,%0" : "=j"(direction) : "r"(v), "j"(v));
    Vec d = v;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, direction, inv, direction);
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

extern "C" {
extern const Name D_007336B0, D_007336D0, D_006D3230;
extern const u8 PowerLoader_VanishContinuation_vtable[];
extern s8 D_00733B70;
extern Handler D_00733BA0;
extern u8 gameRandom[];
Matrix *Puppet_getNodeMatrices(Model *);
s32 Puppet_getNodeCount(Model *);
s32 Random_int(void *, s32, s32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void PowerLoader_releaseRider(void *);
s32 Puppet_getMarkMatrixByName(Model *, const Name *, Matrix *);
s32 powerLoader_playSound(Name *, Vec, f32);
extern const Name D_00734230, D_006D47D0;
extern const u8 enemy_MonkeyRobot_VanishContinuation_vtable[];
extern s8 D_007349C0;
extern Handler D_007349F0;
void enemy_MonkeyRider_dismount(void *);
void Puppet_setMatrix(Model *, Matrix *);
s32 srb_playSound(Name *, Vec, f32);
extern const Name D_00734BB0, D_00734BD0, D_006D5150;
extern const u8 enemy_MonkeyUfo_VanishContinuation_vtable[];
extern s8 D_00735130;
extern Handler D_00735178;
s32 sufo_playSound(Name *, Vec, f32);
}

struct Part { u8 pad[8]; Model *model; };

static inline void startEffect(Model *model, Matrix &m, Name &first, Result &result, const Name &key)
{
    Matrix *bones = Puppet_getNodeMatrices(model);
    s32 count = Puppet_getNodeCount(model);
    first = key;
    Matrix *world = Puppet_getMatrix(model);
    Matrix *bone = &bones[Random_int(gameRandom, 0, count)];
    Matrix_construct(&m);
    Matrix_multiply(&m, world, bone);
    effects_playWithMatrix(&result, &first, &m);
}

/* matching device: inline the vector operations to keep the direction and axis in registers. */
static inline __attribute__((always_inline))
s128 scatterAxis(Piece *piece, const s128 &source, const Vec &origin, Vec &axis)
{
    LoosePart_release(piece);
    /* matching device: keep the indexed center in s0 and load the origin second. */
    register s128 center asm("s0") = source;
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
    axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(dir, up), up, dir);
    /* matching device: leave the direction live until the cross product is complete. */
    asm("" : "+r"(saved) : "j"(dir), "j"(axis));

    return saved;
}

static inline void pushPoints(Piece *piece, s128 direction, bool useT5)
{
    /* matching device: keep the horizontal direction in s4. */
    register s128 saved asm("s4") = direction;
    /* matching device: reload s4 into vf2 and scale into a separate register. */
    asm("" : "+r"(saved));
    register Vec out asm("vf2") = (Vec)saved;
    asm("" : "+j"(out));
    Vec speed = scale(out, game_pictureTime);
    asm("" : "+j"(speed) : "j"(out));
    if (useT5) {
        /* matching device: reuse t5 for the drift once the first scale has finished. */
        register f32 drift asm("t5") = 50.0f;
        asm("" : "+r"(drift) : "j"(speed));
        SoftBall_addVelocity(piece->points, scale(speed, drift));
    } else {
        /* matching device: reuse t6 for the drift once the first scale has finished. */
        register f32 drift asm("t6") = 50.0f;
        asm("" : "+r"(drift) : "j"(speed));
        SoftBall_addVelocity(piece->points, scale(speed, drift));
    }
    Vec vertical;
    /* matching device: reserve a vector for the masked writes to XZW and then Y. */
    asm("" : "=j"(vertical));
    vertical = __builtin_mips5900_vsub(13, unit, unit, vertical);
    vertical = __builtin_mips5900_vaddbc(2, unit, unit, 8, vertical);
    SoftBall_addVelocity(piece->points, scale(scale(vertical, game_pictureTime), 100.0f));
}

/* Field names inferred from model, state and point updates. */
struct Actor_001A19B8 {
    u8 pad0[0x10], part[0x1C];
    Param *param;
    Model *model;
    u8 pad34[0x5A0];
    f32 time, duration;
    s32 state;
    u8 pad5E0[8];
    Handler *handler;
    u8 pad5EC[0x2C], action[0xD0];
    s32 enabled;
    u8 pad6EC[0x20C];
    Model *secondary;
    u8 pad8FC[0x2F4];
    Piece pieces[19];
    u8 pad2F90[12];
    bool flag;
};

/* Triggers explosions on timer ticks and, at zero, drops items, releases any rider, scatters 19 parts and schedules
 * disappearance after three seconds. */
extern "C" void PowerLoader_DestructionTimerContinuation_run(void *, void *, Actor_001A19B8 *self)
{
    Model *model = self->model;
    Result result;
    Name first;
    Matrix m;
    startEffect(model, m, first, result, D_007336B0);
    Name second;
    Matrix basis, rotation, copy, temp;
    Name last;
    if (!self->state) {
        if (!D_00733B70) {
            D_00733BA0.table = PowerLoader_VanishContinuation_vtable;
            D_00733B70 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00733BA0;
        enemy_ActionMachine_dispatch(self->action, 3);
        Name *arg = &second;
        second = D_007336D0;
        effects_playWithMatrix(&result, arg, Puppet_getMatrix(model));
        Puppet_setCulling(model, 0);
        model->flagAC = false;
        if (self->enabled) {
            Puppet_show(self->secondary, 0);
            PowerLoader_releaseRider(self->part);
        }
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(model, enemy_getCenterMarkName(), &m);
        dropItems(&m.pos, 0, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 19; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -game_pictureTime;
            Matrix_construct(&rotation);
            angle *= 0.5f;
            Vec xyz = scale(axis, fastSin(angle));
            Vec q = simd_withW(xyz, fastCos(angle));
            Matrix_construct(&temp);
            copy = *Matrix_fromQuaternion(&temp, q);
            rotation = copy;
            basis = rotation;
            SoftBall_setSpin(piece->points, &basis.x);

            pushPoints(piece, saved, false);
        }
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D3230;
        powerLoader_playSound(arg, pos, 1.0f);
    }
}

/* Field names inferred from model, state and point updates. */
struct Actor_001ADE20 {
    u8 pad0[0x44];
    Param *param;
    Model *model;
    u8 pad4C[0x688];
    f32 time, duration;
    s32 state;
    u8 pad6E0[8];
    Handler *handler;
    u8 action[0xE7];
    bool enabled;
    u8 pad7D4[0x31C];
    Part part;
    u8 padAFC[0xFAC];
    bool flag1AA8;
    u8 pad1AA9[0x67];
    Piece pieces[19];
    u8 pad3EB0[12];
    bool flag;
};

/* Plays an explosion at a random joint each tick and on the final tick scatters parts, drops items, releases the rider
 * and schedules disappearance. */
extern "C" void enemy_MonkeyRobot_DestructionTimerContinuation_run(void *, void *, Actor_001ADE20 *self)
{
    Model *model = self->model;
    Result result;
    Name first;
    Matrix m;
    startEffect(model, m, first, result, D_00734230);
    Matrix basis, rotation, copy, temp;
    Name last;
    if (!self->state) {
        if (!D_007349C0) {
            D_007349F0.table = enemy_MonkeyRobot_VanishContinuation_vtable;
            D_007349C0 = 1;
        }
        self->handler = &D_007349F0;
        self->duration = 5.0f;
        self->time = 5.0f;
        self->state = 1;
        enemy_ActionMachine_dispatch(self->action, 3);
        Puppet_setCulling(model, 0);
        model->flagAC = false;
        model->flagA2 = false;
        model->state = 0;
        self->enabled = true;
        self->flag1AA8 = false;
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(model, enemy_getCenterMarkName(), &m);
        dropItems(&m.pos, 1, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 19; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -game_pictureTime;
            Matrix_construct(&rotation);
            angle *= 0.5f;
            Vec xyz = scale(axis, fastSin(angle));
            Vec q = simd_withW(xyz, fastCos(angle));
            Matrix_construct(&temp);
            copy = *Matrix_fromQuaternion(&temp, q);
            rotation = copy;
            basis = rotation;
            SoftBall_setSpin(piece->points, &basis.x);

            pushPoints(piece, saved, true);
        }
        {
            Part *target = &self->part;
            /* matching device: keep the second model in s3 through both calls. */
            register Model *other asm("s3") = self->part.model;
            Puppet_show(other, 0);
            Puppet_setMatrix(other, &m);
            enemy_MonkeyRider_dismount(target);
        }
        cameras_shake(1.0f, 10.0f, 1.0f, 0.0f);
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D47D0;
        srb_playSound(arg, pos, 1.0f);
    }
}

/* Field names inferred from model, state and point updates. */
struct Actor_001B230C {
    u8 pad0[0x30];
    Param *param;
    Model *model;
    u8 pad38[0x614];
    f32 time, duration;
    s32 state;
    u8 pad658[8];
    Handler *handler;
    u8 action[0xAD];
    bool enabled;
    u8 pad712[0x1BE];
    Part part;
    u8 pad8DC[0x324];
    Piece pieces[7];
    u8 pad1920[12];
    bool flag;
};

/* Plays explosions on timer ticks and on the final tick scatters seven parts, drops items, releases any rider and
 * schedules disappearance. */
extern "C" void enemy_MonkeyUfo_DestructionTimerContinuation_run(void *, void *, Actor_001B230C *self)
{
    Model *model = self->model;
    Result result;
    Name first;
    Matrix m;
    startEffect(model, m, first, result, D_00734BB0);
    Name second;
    Matrix basis, rotation, copy, temp;
    Name last;
    if (!self->state) {
        if (!D_00735130) {
            D_00735178.table = enemy_MonkeyUfo_VanishContinuation_vtable;
            D_00735130 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00735178;
        enemy_ActionMachine_dispatch(self->action, 3);
        Name *arg = &second;
        second = D_00734BD0;
        effects_playWithMatrix(&result, arg, Puppet_getMatrix(model));
        Puppet_setCulling(model, 0);
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(model, enemy_getCenterMarkName(), &m);
        dropItems(&m.pos, 0, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 7; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -game_pictureTime;
            Matrix_construct(&rotation);
            angle *= 0.5f;
            Vec xyz = scale(axis, fastSin(angle));
            Vec q = simd_withW(xyz, fastCos(angle));
            Matrix_construct(&temp);
            copy = *Matrix_fromQuaternion(&temp, q);
            rotation = copy;
            basis = rotation;
            SoftBall_setSpin(piece->points, &basis.x);

            pushPoints(piece, saved, false);
        }
        if (self->enabled) {
            Part *target = &self->part;
            /* matching device: keep the second model in s3 through both calls. */
            register Model *other asm("s3") = self->part.model;
            Puppet_show(other, 0);
            Puppet_setMatrix(other, &m);
            enemy_MonkeyRider_dismount(target);
        }
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D5150;
        sufo_playSound(arg, pos, 1.0f);
    }
}

static inline Vec sineScale(Vec axis, f32 sine)
{
    /* matching device: multiply into the register carrying the sine. */
    register Vec v asm("vf1") = __builtin_mips5900_vpromotef(sine);
    asm("vmulx.xyzw %0,%1,%0x" : "+j"(v) : "j"(axis));
    return v;
}

static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

struct Step;
struct Callback;
struct Methods {
    u8 pad[0x40];
    s32 (*update)(Callback *, Step *);
};
struct Callback { Methods *methods; };
struct Step { Callback *handler; };
struct ScatterPose { Point points[12]; u8 pad180[0x50]; };

/* Field names inferred from the timed rotation and transition to the individual pieces. */
struct Actor_0019818C {
    u8 pad0[4];
    s32 id;
    u8 pad8[12];
    Model *model;
    u8 pad18[0x484];
    Step step;
    u8 pad4A0[0x30];
    f32 timer;
    u8 pad4D4[0x550];
    f32 distance;
    u8 padA28[8];
    Vec axis;
    ScatterPose pose;
    bool active;
    u8 padC11[15];
    Piece pieces[19];
    u8 pad2FC0[12];
    bool flag;
};

extern "C" {
void SoftBall_place(Point *, const Matrix *);
s32 SoftBall_collide(ScatterPose *, ScatterPose *, s32, s32, s32);
void LoosePart_update(Piece *);
}

/* Moves the crashing puppet until impact, scatters 19 pieces on collision and updates the debris on subsequent frames
 * while advancing the destruction timer. */
extern "C" s32 SkyGenerator_updateDestruction(Actor_0019818C *self)
{
    Matrix m, product, basis, rotation, copy, temp;
    Matrix_construct(&m);
    if (!self->active) {
        if (self->timer > 0.0f) {
            Matrix *world = Puppet_getMatrix(self->model);
            __builtin_memcpy(&m, world, 0x30);
            m.pos = unit;
            Vec axis = self->axis;
            f32 angle = -game_pictureTime;
            Matrix_construct(&rotation);
            angle *= 0.5f;
            Vec xyz = sineScale(axis, fastSin(angle));
            Vec q = simd_withW(xyz, fastCos(angle));
            Matrix_construct(&temp);
            copy = *Matrix_fromQuaternion(&temp, q);
            rotation = copy;
            basis = rotation;
            Matrix_construct(&product);
            Matrix_multiply(&product, &basis, &m);
            /* matching device: load the first row before the model, then copy all four rows with integer transfers. */
            s128 first;
            __builtin_memcpy(&first, &product.x, sizeof(first));
            asm("" : "+r"(first) : : "memory");
            Model *model = self->model;
            __builtin_memcpy(&m.x, &first, sizeof(first));
            __builtin_memcpy((u8 *)&m + 0x10, (u8 *)&product + 0x10, 0x30);
            Matrix *current = Puppet_getMatrix(model);
            __builtin_memcpy(&m.pos, &current->pos, sizeof(m.pos));
            self->timer -= game_pictureTime;
        } else {
            m = *Puppet_getMatrix(self->model);
        }
        {
            /* matching device: finish the vf1 to vf2 normalization before reading the movement distance. */
            register Vec v asm("vf1") = m.z;
            register Vec n asm("vf2") = unitVector(v);
            asm("" : "+j"(n) : "j"(v) : "memory");
            /* matching device: load the distance into t5 and the model into a0 before setting a1. */
            register f32 dist asm("t5") = self->distance;
            Model *model = self->model;
            asm("" : "+r"(model), "+r"(dist) : : "a1");
            /* matching device: form the matrix pointer before moving the distance to VU0. */
            register Matrix *ptr asm("a1") = &m;
            asm("" : "+r"(dist) : "r"(ptr));
            Vec delta = scale(n, dist);
            m.pos = __builtin_mips5900_vadd(15, m.pos, delta, m.pos);
            Puppet_setMatrix(model, ptr);
        }

        /* matching device: keep the scale in vf4 across the three interleaved normalizations. */
        register Vec factor asm("vf4");
        {
            /* matching device: load X into vf1 before promoting the scale. */
            register Vec v asm("vf1") = m.x;
            Vec d = unitVector(v);
            factor = __builtin_mips5900_vpromotef(20.0f);
            Vec out = __builtin_mips5900_vmulbc(15, d, factor, 1, d);
            m.x = out;
        }
        {
            /* matching device: start Y in vf3 while X is still live. */
            register Vec v asm("vf3") = m.y;
            Vec d = unitVector(v);
            Vec out = __builtin_mips5900_vmulbc(15, d, factor, 1, d);
            m.y = out;
        }
        {
            /* matching device: reuse vf2 for Z after saving X. */
            register Vec v asm("vf2") = m.z;
            Vec d = unitVector(v);
            /* matching device: write the final scaled row in vf1 while the unit direction is live. */
            register Vec out asm("vf1") = __builtin_mips5900_vmulbc(15, d, factor, 1, d);
            asm("" : "+j"(out) : "j"(d));
            m.z = out;
        }
        SoftBall_place(self->pose.points, &m);
        if (SoftBall_collide(&self->pose, &self->pose, 0, self->id, 0)) {
            Puppet_setCulling(self->model, 0);
            Model *model = self->model;
            model->flagA2 = false;
            model->flagAC = false;
            model->state = 0;
            self->flag = false;
            Matrix_construct(&temp);
            Puppet_getMarkMatrixByName(self->model, enemy_getCenterMarkName(), &temp);
            for (s32 i = 0; i < 19; ++i) {
                Piece *piece = &self->pieces[i];
                Vec axis;
                /* matching device: preserve the direction in s4 through the matrix calls. */
                register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, temp.pos, axis);
                f32 angle = -game_pictureTime;
                Matrix_construct(&rotation);
                angle *= 0.5f;
                Vec xyz = scale(axis, fastSin(angle));
                Vec q = simd_withW(xyz, fastCos(angle));
                Matrix_construct(&product);
                basis = *Matrix_fromQuaternion(&product, q);
                rotation = basis;
                copy = rotation;
                SoftBall_setSpin(piece->points, &copy.x);
                pushPoints(piece, saved, true);
            }
            self->active = true;
            cameras_shake(1.0f, 10.0f, 1.0f, 0.0f);
        }
    } else {
        for (s32 i = 0; i < 19; ++i)
            LoosePart_update(&self->pieces[i]);
    }
    Callback *handler = self->step.handler;
    handler->methods->update(handler, &self->step);
    return 0;
}
