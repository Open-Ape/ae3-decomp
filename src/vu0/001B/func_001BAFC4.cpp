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

/* matching device: inline the loop body so its four matrices share the caller's frame. */
static inline __attribute__((always_inline)) void scatter(u8 *part, s32 offset, const Vec &origin)
{
    Piece *piece = (Piece *)(part + offset);

    func_00180300(piece);
    /* matching device: use the indexed byte offset for the center in s0 and load the origin second. */
    register s128 center asm("s0") = *(s128 *)(part + offset + 0x180);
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
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(dir, up), up, dir);
    /* matching device: leave the direction live until the cross product is complete. */
    asm("" : "+r"(saved) : "j"(dir), "j"(axis));

    f32 angle = -D_00635488;
    Matrix basis, rotation, copy, temp;
    func_00441F40(&rotation);
    angle *= 0.5f;
    Vec xyz = scale(axis, func_0036DA14(angle));
    Vec q = func_0044C3C8(xyz, func_0036DBF4(angle));
    func_00441F40(&temp);
    copy = *func_00359E74(&temp, q);
    rotation = copy;
    basis = rotation;
    func_001853CC(piece->points, &basis.x);

    /* matching device: reload s4 into vf2 and scale into a separate register. */
    asm("" : "+r"(saved));
    register Vec out asm("vf2") = (Vec)saved;
    asm("" : "+j"(out));
    Vec speed = scale(out, D_00635488);
    asm("" : "+j"(speed) : "j"(out));
    func_001853A4(piece->points, scale(speed, 50.0f));
    Vec vertical;
    /* matching device: reserve a vector for the masked writes to XZW and then Y. */
    asm("" : "=j"(vertical));
    vertical = __builtin_mips5900_vsub(13, unit, unit, vertical);
    vertical = __builtin_mips5900_vaddbc(2, unit, unit, 8, vertical);
    func_001853A4(piece->points, scale(scale(vertical, D_00635488), 100.0f));
}

extern "C" {
extern const Name D_006D6420, D_006D6440, D_006D6460, D_00735420;
extern const u8 D_006AD490[], D_0063F570[];
extern s8 D_00735AE0;
extern Handler D_00735B50;
Matrix func_00277E6C(Model *, const Name *);
s32 func_001B35E4(Name *, Vec, f32);
void func_00182FC8(void *, s32);
void func_00277138(Model *, Name *, Name *);
void func_001B3F7C(void *);
s32 func_00207F84();
s32 func_0032161C();
void *func_003216BC();
void func_0020B784(void *, const void *);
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

extern "C" void func_001BAFC4(void *, void *, Actor *self)
{
    Model *model = self->model;
    Matrix m = func_00277E6C(model, func_004A06CC());
    Vec pos = self->model->pos;
    Name first;
    Name *arg = &first;
    first = D_006D6420;
    func_001B35E4(arg, pos, 1.0f);
    func_00182FC8(self->effect, 2);
    if (!self->state) {
        if (!D_00735AE0) {
            D_00735B50.table = D_006AD490;
            D_00735AE0 = 1;
        }
        self->duration = 3.0f;
        self->time = 3.0f;
        self->state = 1;
        self->handler = &D_00735B50;
        func_0018B5E8(self->action, 3);
        first = D_006D6440;
        Name second;
        Name *other = &second;
        second = D_006D6460;
        func_00277138(model, other, &first);
        Result result;
        Result *out = &result;
        Name name;
        Name *argName = &name;
        name = D_00735420;
        func_0016563C(out, argName, func_00275FF8(model));
        func_00275EB8(model, 0);
        func_0027651C(self->secondary, 0);
        func_0020A7C8(&m.pos, 1, self->param->id, 0);
        self->flag = false;
        for (s32 i = 0; i < 20; ++i)
            scatter((u8 *)self + i * sizeof(Piece), 0x1000, m.pos);
        func_001B3F7C(self->part);
        if (!func_00207F84() && func_0032161C())
            func_0020B784(func_003216BC(), D_0063F570);
        func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
    }
}
