#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
typedef float V __attribute__((vector_size(16)));

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Matrix {
    u128 r[4];
    Matrix() { func_00441F40(this); }
    const V &row(s32 i) const { return *(const V *)&r[i]; }
    V &row(s32 i) { return *(V *)&r[i]; }
};
struct Player;
/* matching device: the last two arguments are names passed by reference. */
extern "C" void func_00275460(Player *, Obj *, u128, u128, const Pair &, const Pair &) throw();
struct Player {
    u8 pad00[0xAC];
    bool flagAC;
    u8 padAD[0x43];
    bool flagF0;
    u8 padF1[0x8E];
    u8 end;
};
struct Params {
    u8 pad00[0x60];
    Pair first;
    u8 pad80[0xA0];
    Pair second;
    u8 pad140[0x40];
    f32 maxSpeed;
    f32 minSpeed;
    f32 angle;
    f32 maxY;
    f32 minY;
    u8 pad194[0x4];
    f32 gravity;
    f32 time;
    f32 scale;
};
struct Obj {
    void *methods;
    u8 pad04[0x54];
    void *secondary;
    u8 pad5C[0x4];
    u128 position;
    u128 velocity;
    u128 acceleration;
    Params *params;
    Params *copy;
    s32 state[5];
    u8 padAC[0x4];
    Matrix matrix;
    void *source;
    u8 padF4[0x4];
    Player *player;
    bool active;
    u8 padFD[0x3];
    f32 time;
    f32 duration;
    u8 pad108[0x10];
    s32 count;
    u8 pad11C[0x4];
    u64 id;
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32) throw();
s32 func_00238D48(u128, Pair *) throw();
extern s64 D_006A2F28;
static inline s64 nextId() { return D_006A2F28++; }
void func_0020AE70(Obj *, const char *, s32, void *, s32) throw();
void *func_00246F88(const char *, s32) throw();
Pair func_0035AB88(const char *) throw();
/* matching device: the unused vector pointer result keeps the matrix stores in row order. */
V *func_00441F70(Matrix *, const Matrix *, const Matrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
extern u8 D_006AE988[];
extern const char D_006E9D10[], D_006E9D20[];
s32 func_001D3054() throw();
Params *func_001D3010(void *, const Pair &) throw();
f32 func_0036DA14(f32) throw();
f32 func_0036DBF4(f32) throw();
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32) throw();
u128 func_0044BD80(u128, s32, f32) throw();
Matrix func_00238DF8(u128) throw();
static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
    return Matrix(m);
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}
static inline V transform(const Matrix &m, V v)
{
    V t = __builtin_mips5900_vmulbc(15, m.row(0), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.row(1), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row(2), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.row(3), v, 8, t);
}
/* matching device: the read side holds a rebindable pointer and the write side a fixed one. Both refer to the
   same word; the difference orders the stores of the two references. */
struct LaneValue {
    const u128 *v;
    const s32 index;
    LaneValue(const u128 *p, s32 i) : v(p), index(i) {}
    operator f32() const
    {
        u128 shifted;
        f32 x;
        /* matching device: shift the lane into the low word after the VU transfer latency. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(*v));
        asm("sll %0,%1,0" : "=r"(x) : "r"(shifted));
        return x;
    }
};
struct Lane {
    u128 *const v;
    const s32 index;
    Lane(u128 *p, s32 i) : v(p), index(i) {}
    void operator=(f32 f) const
    {
        u128 &target = *v;
        target = func_0044BD80(target, index, f);
    }
};
extern const char D_006E9D38[];

void func_004F4C60(Obj *self, void *owner, const char *key, u128 position, u128 direction, void *source)
{
    func_0020AE70(self, D_006E9D10, 0x130, owner, 7);
    self->methods = D_006AE988;
    self->secondary = D_006AE988 + 0x38;
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    func_00441F40(&self->matrix);
    self->source = source;
    self->id = nextId();
    void *db = func_00246F88(D_006E9D20, func_001D3054());
    self->params = func_001D3010(db, func_0035AB88(key));
    self->copy = 0;
    self->position = position;
    self->acceleration = MakeVec4(0.0f, -self->params->gravity, 0.0f, 0.0f);
    f32 angle = func_0036F548(D_00698E48, -self->params->angle, self->params->angle);
    f32 speed = func_0036F548(D_00698E48, self->params->minSpeed, self->params->maxSpeed);
    f32 lift = func_0036F548(D_00698E48, self->params->minY, self->params->maxY);
    Matrix result = func_00238DF8(direction) * rotateY(angle);
    self->matrix.row(0) = result.row(0);
    self->matrix.row(1) = result.row(1);
    self->matrix.row(2) = result.row(2);
    self->matrix.row(3) = result.row(3);
    u128 forward = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    V axis = transform(result, (V)forward);
    self->velocity = (u128)__builtin_mips5900_vmulf(15, axis, speed, axis);
    Lane(&self->velocity, 1) = LaneValue(&self->velocity, 1) + lift;
    self->count = 0;
    self->duration = self->time = self->params->time + func_0036F548(D_00698E48, -0.1f, 0.1f);
    Player *player = (Player *)operator new(sizeof(Player));
    func_00275460(player, self, MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), forward, func_0035AB88(D_006E9D38), func_0035AB88(D_006E9D38));
    self->player = player;
    player->flagF0 = false;
    player->flagAC = false;
    {
        u128 up = MakeVec4(0.0f, 1.0f, 0.0f, 0.0f);
        Pair params = self->params->first;
        Handle out;
        func_00238C80(&out, self->position, &params, up, self->params->scale);
        params = self->params->second;
        func_00238D48(self->position, &params);
    }
    self->active = false;
}
}
