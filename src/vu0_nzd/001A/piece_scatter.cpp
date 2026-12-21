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
extern f32 D_00635488;
void func_00180300(Piece *);
Vec func_00359D08();
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Vec func_0044C3C8(Vec, f32);
Matrix *func_00359E74(Matrix *, Vec);
void func_001853CC(Point *, const Vec *);
void func_001853A4(Point *, Vec);
const Name *func_004A06CC();
s32 func_0018B5E8(void *, s32);
Matrix *func_00275FF8(Model *);
void func_0016563C(Result *, Name *, const Matrix *);
void func_00275EB8(Model *, s32);
void func_0027651C(Model *, s32);
void func_0020A7C8(Vec *, s32, s32, s32);
s32 func_0020C0F8(f32, f32, f32, f32);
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

extern "C" {
extern const f32 D_006D3254;
extern const Name D_007336B0, D_007336D0, D_006D3230;
extern const u8 D_006ABEF8[];
extern s8 D_00733B70;
extern Handler D_00733BA0;
extern u8 D_00698E48[];
Matrix *func_002764E4(Model *);
s32 func_00276370(Model *);
s32 func_0036F508(void *, s32, s32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0019E4DC(void *);
void func_00277D0C(Model *, const Name *, Matrix *);
s32 func_0019DC14(Name *, Vec, f32);
extern const f32 D_006D47F4;
extern const Name D_00734230, D_006D47D0;
extern const u8 D_006AC8B0[];
extern s8 D_007349C0;
extern Handler D_007349F0;
void func_0018887C(void *);
void func_00275F78(Model *, Matrix *);
s32 func_001A73CC(Name *, Vec, f32);
extern const f32 D_006D5174;
extern const Name D_00734BB0, D_00734BD0, D_006D5150;
extern const u8 D_006ACC88[];
extern s8 D_00735130;
extern Handler D_00735178;
s32 func_001AE820(Name *, Vec, f32);
}

struct Part { u8 pad[8]; Model *model; };

static inline void startEffect(Model *model, Matrix &m, Name &first, Result &result, const Name &key)
{
    Matrix *bones = func_002764E4(model);
    s32 count = func_00276370(model);
    first = key;
    Matrix *world = func_00275FF8(model);
    Matrix *bone = &bones[func_0036F508(D_00698E48, 0, count)];
    func_00441F40(&m);
    func_00441F70(&m, world, bone);
    func_0016563C(&result, &first, &m);
}

/* matching device: inline the vector operations to keep the direction and axis in registers. */
static inline __attribute__((always_inline))
s128 scatterAxis(Piece *piece, const s128 &source, const Vec &origin, Vec &axis)
{
    func_00180300(piece);
    /* matching device: keep the indexed center in s0 and load the origin second. */
    register s128 center asm("s0") = source;
    asm("" : "+r"(center) : : "memory");
    register Vec ref asm("vf1") = origin;
    asm("" : "+j"(ref), "+r"(center));
    /* matching device: subtract in vf2 and transfer the result in the call delay slot. */
    register Vec diff asm("vf2") = (Vec)center;
    asm("vsub.xyzw %0,%0,%1" : "+j"(diff) : "j"(ref));
    s128 delta = (s128)diff;
    Vec random = func_00359D08();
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
    Vec speed = scale(out, D_00635488);
    asm("" : "+j"(speed) : "j"(out));
    if (useT5) {
        /* matching device: reuse t5 for the drift once the first scale has finished. */
        register f32 drift asm("t5") = 50.0f;
        asm("" : "+r"(drift) : "j"(speed));
        func_001853A4(piece->points, scale(speed, drift));
    } else {
        /* matching device: reuse t6 for the drift once the first scale has finished. */
        register f32 drift asm("t6") = 50.0f;
        asm("" : "+r"(drift) : "j"(speed));
        func_001853A4(piece->points, scale(speed, drift));
    }
    Vec vertical;
    /* matching device: reserve a vector for the masked writes to XZW and then Y. */
    asm("" : "=j"(vertical));
    vertical = __builtin_mips5900_vsub(13, unit, unit, vertical);
    vertical = __builtin_mips5900_vaddbc(2, unit, unit, 8, vertical);
    func_001853A4(piece->points, scale(scale(vertical, D_00635488), 100.0f));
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

extern "C" void func_001A19B8(void *, void *, Actor_001A19B8 *self)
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
            D_00733BA0.table = D_006ABEF8;
            D_00733B70 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00733BA0;
        func_0018B5E8(self->action, 3);
        Name *arg = &second;
        second = D_007336D0;
        func_0016563C(&result, arg, func_00275FF8(model));
        func_00275EB8(model, 0);
        model->flagAC = false;
        if (self->enabled) {
            func_0027651C(self->secondary, 0);
            func_0019E4DC(self->part);
        }
        func_00441F40(&m);
        func_00277D0C(model, func_004A06CC(), &m);
        func_0020A7C8(&m.pos, 0, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 19; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -D_00635488;
            func_00441F40(&rotation);
            /* matching device: address the half-angle factor through t6. */
            register const f32 *half asm("t6") = &D_006D3254;
            asm("" : "+r"(half));
            angle *= *half;
            Vec xyz = scale(axis, func_0036DA14(angle));
            Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
            func_00441F40(&temp);
            copy = *func_00359E74(&temp, q);
            rotation = copy;
            basis = rotation;
            func_001853CC(piece->points, &basis.x);

            pushPoints(piece, saved, false);
        }
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D3230;
        func_0019DC14(arg, pos, 1.0f);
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

extern "C" void func_001ADE20(void *, void *, Actor_001ADE20 *self)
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
            D_007349F0.table = D_006AC8B0;
            D_007349C0 = 1;
        }
        self->handler = &D_007349F0;
        self->duration = 5.0f;
        self->time = 5.0f;
        self->state = 1;
        func_0018B5E8(self->action, 3);
        func_00275EB8(model, 0);
        model->flagAC = false;
        model->flagA2 = false;
        model->state = 0;
        self->enabled = true;
        self->flag1AA8 = false;
        func_00441F40(&m);
        func_00277D0C(model, func_004A06CC(), &m);
        func_0020A7C8(&m.pos, 1, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 19; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -D_00635488;
            func_00441F40(&rotation);
            /* matching device: address the half-angle factor through t5. */
            register const f32 *half asm("t5") = &D_006D47F4;
            asm("" : "+r"(half));
            angle *= *half;
            Vec xyz = scale(axis, func_0036DA14(angle));
            Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
            func_00441F40(&temp);
            copy = *func_00359E74(&temp, q);
            rotation = copy;
            basis = rotation;
            func_001853CC(piece->points, &basis.x);

            pushPoints(piece, saved, true);
        }
        {
            Part *target = &self->part;
            /* matching device: keep the second model in s3 through both calls. */
            register Model *other asm("s3") = self->part.model;
            func_0027651C(other, 0);
            func_00275F78(other, &m);
            func_0018887C(target);
        }
        func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D47D0;
        func_001A73CC(arg, pos, 1.0f);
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

extern "C" void func_001B230C(void *, void *, Actor_001B230C *self)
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
            D_00735178.table = D_006ACC88;
            D_00735130 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00735178;
        func_0018B5E8(self->action, 3);
        Name *arg = &second;
        second = D_00734BD0;
        func_0016563C(&result, arg, func_00275FF8(model));
        func_00275EB8(model, 0);
        func_00441F40(&m);
        func_00277D0C(model, func_004A06CC(), &m);
        func_0020A7C8(&m.pos, 0, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 7; ++i) {
            Piece *piece = &self->pieces[i];

            Vec axis;
            /* matching device: preserve the direction in s4 through the matrix calls. */
            register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, m.pos, axis);
            f32 angle = -D_00635488;
            func_00441F40(&rotation);
            /* matching device: address the half-angle factor through t6. */
            register const f32 *half asm("t6") = &D_006D5174;
            asm("" : "+r"(half));
            angle *= *half;
            Vec xyz = scale(axis, func_0036DA14(angle));
            Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
            func_00441F40(&temp);
            copy = *func_00359E74(&temp, q);
            rotation = copy;
            basis = rotation;
            func_001853CC(piece->points, &basis.x);

            pushPoints(piece, saved, false);
        }
        if (self->enabled) {
            Part *target = &self->part;
            /* matching device: keep the second model in s3 through both calls. */
            register Model *other asm("s3") = self->part.model;
            func_0027651C(other, 0);
            func_00275F78(other, &m);
            func_0018887C(target);
        }
    }
    if (self->state % 3 == 0) {
        Vec pos = self->model->pos;
        Name *arg = &last;
        last = D_006D5150;
        func_001AE820(arg, pos, 1.0f);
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
extern const f32 D_006D237C;
void func_0018503C(Point *, const Matrix *);
s32 func_001858E4(ScatterPose *, ScatterPose *, s32, s32, s32);
void func_00180668(Piece *);
}

extern "C" s32 func_0019818C(Actor_0019818C *self)
{
    Matrix m, product, basis, rotation, copy, temp;
    func_00441F40(&m);
    if (!self->active) {
        if (self->timer > 0.0f) {
            Matrix *world = func_00275FF8(self->model);
            __builtin_memcpy(&m, world, 0x30);
            m.pos = unit;
            Vec axis = self->axis;
            f32 angle = -D_00635488;
            func_00441F40(&rotation);
            angle *= 0.5f;
            Vec xyz = sineScale(axis, func_0036DA14(angle));
            Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
            func_00441F40(&temp);
            copy = *func_00359E74(&temp, q);
            rotation = copy;
            basis = rotation;
            func_00441F40(&product);
            func_00441F70(&product, &basis, &m);
            /* matching device: load the first row before the model, then copy all four rows with integer transfers. */
            s128 first;
            __builtin_memcpy(&first, &product.x, sizeof(first));
            asm("" : "+r"(first) : : "memory");
            Model *model = self->model;
            __builtin_memcpy(&m.x, &first, sizeof(first));
            __builtin_memcpy((u8 *)&m + 0x10, (u8 *)&product + 0x10, 0x30);
            Matrix *current = func_00275FF8(model);
            __builtin_memcpy(&m.pos, &current->pos, sizeof(m.pos));
            self->timer -= D_00635488;
        } else {
            m = *func_00275FF8(self->model);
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
            func_00275F78(model, ptr);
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
        func_0018503C(self->pose.points, &m);
        if (func_001858E4(&self->pose, &self->pose, 0, self->id, 0)) {
            func_00275EB8(self->model, 0);
            Model *model = self->model;
            model->flagA2 = false;
            model->flagAC = false;
            model->state = 0;
            self->flag = false;
            func_00441F40(&temp);
            func_00277D0C(self->model, func_004A06CC(), &temp);
            for (s32 i = 0; i < 19; ++i) {
                Piece *piece = &self->pieces[i];
                Vec axis;
                /* matching device: preserve the direction in s4 through the matrix calls. */
                register s128 saved asm("s4") = scatterAxis(piece, self->pieces[i].center, temp.pos, axis);
                f32 angle = -D_00635488;
                func_00441F40(&rotation);
                /* matching device: use t5 for the address of the half-angle factor. */
                register const f32 *half asm("t5") = &D_006D237C;
                asm("" : "+r"(half));
                angle *= *half;
                Vec xyz = scale(axis, func_0036DA14(angle));
                Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
                func_00441F40(&product);
                basis = *func_00359E74(&product, q);
                rotation = basis;
                copy = rotation;
                func_001853CC(piece->points, &copy.x);
                pushPoints(piece, saved, true);
            }
            self->active = true;
            func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
        }
    } else {
        for (s32 i = 0; i < 19; ++i)
            func_00180668(&self->pieces[i]);
    }
    Callback *handler = self->step.handler;
    handler->methods->update(handler, &self->step);
    return 0;
}
