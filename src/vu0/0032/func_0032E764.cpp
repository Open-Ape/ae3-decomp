#include "common.h"
#include "m2c_ee_packed.h"

typedef f32 Vec __attribute__((vector_size(16)));

struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct Matrix { s128 row[4]; };
struct Handle { u16 id, generation; };
struct Effect { s32 a, b; void *link; };
struct Player;
struct Model { u8 pad[8]; Player *player; };
struct Body { u8 pad[4]; Model *model; void *shake; };
struct Slot { u8 pad[4]; Body *body; };
struct Actor { u8 pad[0xE0]; s128 forward; };
struct Owner { u8 pad[4]; Actor *actor; u8 pad8[0x3D]; bool ready; };

/* A value with its two previous samples. */
struct Track {
    f32 speed, delta;
    s32 pad[2];
    s128 value, last, first;
};
struct ScalarTrack {
    f32 speed, delta;
    s32 pad;
    f32 value, last, first;
};
struct Obj {
    u8 pad[0x58];
    Owner *owner;
    Slot *slot;
    Track position;         /* 0x60 */
    ScalarTrack height;     /* 0xA0 */
    u8 padB8[0x68];
    s128 tilt;              /* 0x120 */
    u8 pad130[0x120];
    Track velocity;         /* 0x250 */
    ScalarTrack rise;       /* 0x290 */
    u8 pad2A8[0xAC];
    s32 state;              /* 0x354 */
    s32 side;
    f32 time;
    s32 wait, warning;      /* 0x360 */
    u8 pad368[0xC];
    f32 timer;              /* 0x374 */
    u8 pad378[8];
    u8 link[0x20];          /* 0x380 */
    s32 delay;              /* 0x3A0 */
};

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
/* matching device: the first two arguments are addresses; the definition takes the same words as integers. */
s32 func_00350F54(Name *, const char *, Params *);
void *func_0031B15C(Player *);
void *func_0031AF8C(void *, Name *, s32, f32);
void func_0033AAEC(Body *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_0032ECC0(Obj *);
void func_0032EDF8(Obj *, s32);
/* matching device: the second argument is an address; the definition takes the same word as an integer. */
void func_002464B0(void *, void *, f32, f32);
s32 func_0036F508(void *, s32, s32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(s128 *, const char *);
s128 func_0047DACC(s128, f32);
void *func_00165518(Handle *, s128 *, s128, s128);
Effect *func_0016533C(Handle *);
void func_0032F068(Obj *);
void func_0032F11C(Obj *);
void func_0032F288(Obj *);
void func_003556BC(Track *);
/* matching device: the quadword is passed as an integer; the definition reads the same register as a vector. */
f32 func_0044C3A8(s128);
extern f32 D_00635484, D_00635488;
extern const char D_0070CFA8[], D_0070CFB8[];
extern u8 D_00698E48[], D_00741DA0[];
#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 high)
{
    /* matching device: vf0 supplies one. */
    register Vec unit asm("vf0");
    Vec r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. It writes X only, so r is also an
       input, which gives r its own register. */
    asm volatile("vrnext.x %0,R" : "+j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * high;
}
#endif

void func_0032E764(Obj *self);
}

/* matching device: keep the quotient in a floating-point register between conversions. */
static inline f32 Truncate(f32 value)
{
    f32 result;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(result) : "f"(value));
    return result;
}

static inline f32 Wrap(f32 x, f32 period) { return x - Truncate(x / period) * period; }

/* The zero is a named value so that it stays the first operand of the maximum. */
static inline f32 AtLeastZero(f32 value)
{
    f32 zero = 0.0f;
    return zero >? value;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert Y before restoring the high pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: extract Y from the rotated low words. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

/* The rows are used from registers after both matrices are stored. */
static inline Vec Apply(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, w, v, 8, t);
}

void func_0032E764(Obj *self)
{
    if (self->wait > 0) {
        --self->wait;
        return;
    }
    if (self->timer > 0.0f)
        self->timer = AtLeastZero(self->timer - D_00635488);
    func_0033AAEC(self->slot->body);
    f32 phase = Wrap(self->time + self->side, 2.0f);
    f32 lean = func_0036DA14(phase * 3.14159274f);
    /* matching device: pack the low pair before the zero high pair. */
    s128 low = m2c_ee_ppacw_bits(lean, 0.0f);
    s128 high = m2c_ee_ppacw_bits(0.0f, 0.0f);
    self->tilt = m2c_ee_ppacw(high, low);

    if (!self->state) {
        if (self->warning > 0 && --self->warning == 0) {
            func_0020C0F8(0.2f, 1.0f, D_00635488 * 12.0f, 0.0f);
            self->state = 1;
        }
        func_0032ECC0(self);
        func_0032EDF8(self, 0);
    }
    if (self->state == 1) {
        if (self->owner->ready) {
            Name name;
            Params params;
            Matrix rotation, temp;
            Handle handle;
            s128 key[2];
            func_0031AE0C(&params, 1.0f, 18.0f, 18.0f);
            func_00350F54(&name, D_0070CFA8, &params);
            func_0031AF8C(func_0031B15C(self->slot->body->model->player), &name, 5, 1.0f);
            func_002464B0(self->slot->body->shake, D_00741DA0, 1.0f, 1.0f);
            s32 delay = func_0036F508(D_00698E48, 0, 6) + 1;
            self->delay = (s32)((delay + 0.499999f) * D_00635484 * 0.016666666f);
            f32 angle = (self->side * 2 - 1) * 0.698131621f;
            func_00441F40(&temp);
            f32 s = func_0036DA14(angle);
            f32 c = func_0036DBF4(angle);
            s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
            s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
            s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
            s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
            temp.row[0] = x;
            temp.row[1] = y;
            temp.row[2] = z;
            temp.row[3] = w;
            rotation.row[0] = x;
            rotation.row[1] = y;
            rotation.row[2] = z;
            rotation.row[3] = w;
            Vec v = Apply((Vec)x, (Vec)y, (Vec)z, (Vec)w, scale((Vec)self->owner->actor->forward, 2.0f));
#ifdef VERSION_SCPS_15096
            v = (Vec)SetY((s128)v, Random(2.0f));
#else
            v = (Vec)SetY((s128)v, func_0036F548(D_00698E48, 0.0f, 2.0f));
#endif
            s128 flat = SetY((s128)v, 0.0f);
            f32 up = GetY((s128)v);
            self->velocity.speed = self->velocity.delta = 0.0f;
            self->velocity.last = self->velocity.first = self->velocity.value = flat;
            self->rise.speed = self->rise.delta = 0.0f;
            self->rise.last = self->rise.first = self->rise.value = up;
            func_0035AB88(key, D_0070CFB8);
            s128 spot = func_0047DACC(self->position.value, self->height.value);
            func_00165518(&handle, key, spot, m2c_ee_vec4_bits(3.0f, 3.0f, 3.0f, 0.0f));
            Effect *effect = func_0016533C(&handle);
            effect->b = 0;
            effect->a = -1;
            Effect *other = func_0016533C(&handle);
            /* matching device: these two empty statements keep the link address
             * ahead of the state store and the link store after it. */
            asm("" : "+r"(other));
            u8 *link = self->link;
            asm("" : "+r"(other));
            self->state = 3;
            other->link = link;
        } else {
            func_0032ECC0(self);
            func_0032EDF8(self, 0);
        }
    }
    s32 state = self->state;
    if (state == 2)
        func_0032F068(self);
    else if (state == 3)
        func_0032F11C(self);
    else if (state == 4)
        func_0032F288(self);
    func_003556BC(&self->position);
    s128 step = SetY(self->velocity.value, self->rise.value);
    self->position.value = (s128)__builtin_mips5900_vadd(15, (Vec)self->position.value, (Vec)SetY(step, 0.0f), (Vec)self->position.value);
    s128 ground = func_0047DACC(self->position.value, 0.0f);
    self->position.last = self->position.first = self->position.value = ground;
    self->position.speed = self->position.delta = 0.0f;
    f32 up = self->height.value + func_0044C3A8(step);
    self->height.last = self->height.first = self->height.value = up;
    self->height.speed = self->height.delta = 0.0f;
    self->time += D_00635488;
}
