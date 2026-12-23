/* Text command handler: compares the first argument with the known names and starts a sound, toggles the settings,
   spawns a piece towards the target or controls one of the three items. Layout inferred from the accesses. */
#include "common.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* The halves are vectors: their reads and writes order against every other access. */
struct Name {
    Words lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf((s128)lo, (s128)n.lo) && equalHalf((s128)hi, (s128)n.hi); }
};

struct Item {
    u8 pad[0xA0], field[0x30];
};

extern "C" {
void func_0035AB88(Name *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void func_0017D1F0(Item *, void *, const char *, s32, void *);
void func_0017DA00(Item *, s32);
void func_0017DA10(Item *, f32);
void func_00239624(void *);
}

/* matching device: -mvu0-use-vf1-vf31 schedules vectors and -fforce-addr separates address calculations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: the constant homogeneous unit vector. */
register Vec unit asm("vf0");
struct Matrix { Vec x, y, z, pos; };
struct Model {
    u8 pad0[24];
    void *context;
    u8 pad1C[36];
    s128 origin;
};
struct Point { u8 pad[32]; Vec pos; };
struct Settings {
    u8 pad[32];
    Name key;
    u8 pad40[36];
    f32 radius;
    u8 pad68[8];
    f32 time;
};
struct Piece {
    u8 data[0x360];
    void *owner;
    u8 pad364[8];
    f32 time;
    u8 pad370[32];
};

/* Fields inferred from command parsing and piece initialization. */
struct State {
    u8 pad[16], list[4];
    void *owner;
    u8 pad18[12];
    Model *model;
    u8 pad28[1264 - 40];
    Item items[3];
    u8 pad760[104];
    Settings *settings;
    u8 pad7CC[8];
    s32 count;
    u8 pad7D8[9];
    bool flag;
    u8 pad7E2[74];
    u8 data[8];
    Point *target;
    u8 pad838[408];
    f32 speed;
    u8 pad9D4[80];
    f32 duration;
};
struct Owner { void *table; State *state; };

extern "C" {
extern const Name D_006D2080, D_006D20A0, D_006D20C0, D_006D20E0;
extern const Name D_006D2100, D_006D2120, D_006D2140, D_006D2160;
extern const Name D_006D2180, D_006D21A0, D_006D21C0, D_006D21E0;
extern const Name D_006D2200, D_006D2240;
/* matching device: not const, so the reads of this name stay ordered with the stores around them. */
extern Name D_006D2220;
extern char D_006D2260[], D_006D2268[], D_006D2270[], D_006D2278[];

extern u8 D_00698E48[];
s32 func_00195F18(const Name *, s128, f32);
void func_00181AE4(Settings **);
void func_00181BB8(Settings **);
Matrix func_00277E6C(Model *, Name *);
f32 func_0036F548(void *, f32, f32);
f32 func_0036F4D4(void *);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);
s128 func_00181BF0(const Vec *, const Vec *, f32);
f32 func_00271EB8();
void func_0018210C(Piece *, void *, const Vec *, const Vec *, const Name *, const Name *, void *, f32, f32);
/* matching device: the matched definition declares only the first argument. */
void func_001826B0(Piece *, Name *, Name *);
s32 func_00196A0C(void *, Piece *);
}

static inline Vec direction(f32 x, f32 y, f32 z)
{
    Words xy, zw;
    /* matching device: pack the horizontal direction and the homogeneous lane. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" void func_001972AC(Owner *self, s32, s32, const char **args)
{
    Name key, resource, other;
    Matrix matrix;
    Name a, b, c;
    Vec pos, velocity;
    func_0035AB88(&key, args[0]);
    resource = D_006D2080;
    if (key == resource) {
        if (!strcmp(args[1], D_006D2260)) {
            s128 origin = self->state->model->origin;
            other = D_006D20A0;
            func_00195F18(&other, origin, 1.0f);
            self->state->duration = atoi(args[2]);
        }
        return;
    }
    other = D_006D20C0;
    if (key == other) {
        if (!strcmp(args[1], D_006D2268))
            func_00181AE4(&self->state->settings);
        else if (!strcmp(args[1], D_006D2270))
            func_00181BB8(&self->state->settings);
        return;
    }
    other = D_006D20E0;
    if (key == other) {
        Settings *settings = self->state->settings;
        func_0035AB88(&resource, args[1]);
        new (&matrix) Matrix(func_00277E6C(self->state->model, &resource));
        if (self->state->target) {
            /* matching device: copy the target position through a general register. */
            *(s128 *)&pos = *(s128 *)&self->state->target->pos;
            if (settings) {
                f32 zero = 0.0f;
                f32 low = -3.14159274f;
                f32 angle = func_0036F548(D_00698E48, low, 3.14159274f);
                f32 radius = settings->radius * func_0036F4D4(D_00698E48);
                f32 x = func_0036DBF4(angle);
                Vec dir = direction(x, zero, func_0036DA14(angle));
                Vec offset = __builtin_mips5900_vmulf(15, dir, radius, dir);
                pos = __builtin_mips5900_vadd(15, pos, offset, pos);
            }
            velocity = (Vec)func_00181BF0(&matrix.pos, &pos, self->state->speed);
        } else {
            Vec forward, t;
            forward = __builtin_mips5900_vsub(11, unit, unit, forward);
            forward = __builtin_mips5900_vaddbc(4, unit, unit, 8, forward);
            t = __builtin_mips5900_vmulbc(15, matrix.x, forward, 1, t);
            t = __builtin_mips5900_vmaddbc(15, t, matrix.y, forward, 2, t);
            Vec out;
            out = __builtin_mips5900_vmaddbc(15, t, matrix.z, forward, 4, out);
            velocity = __builtin_mips5900_vmulf(15, out, 100.0f, out);
        }
        resource = D_006D2100;
        s32 useKey = (a = D_006D2120, settings->key == a) ||
            (b = D_006D2140, settings->key == b) ||
            (c = D_006D2160, settings->key == c);
        if ((u8)useKey)
            resource = settings->key;

        Piece *piece = new Piece;
        void *context = self->state->model->context;
        func_0018210C(piece, context, &matrix.pos, &velocity, &settings->key,
                      &resource, self->state->owner, 2.0f, func_00271EB8());
        piece->owner = self->state->data;
        piece->time = settings->time;
        c.lo = D_006D2180.lo;
        c.hi = D_006D2180.hi;
        if (settings->key == c) {
            Name *pb = &b;
            Name *pa = &a;
            b = D_006D21A0;
            a = D_006D21C0;
            func_001826B0(piece, pa, pb);
            b = D_006D21E0;
            a = D_006D2200;
            func_001826B0(piece, pa, pb);
        }
        self->state->count++;
        func_00196A0C(self->state->list, piece);
        State *state = self->state;
        state->flag = false;
        s128 origin = state->model->origin;
        /* matching device: only the low half is read as a constant quadword; this orders the four copies. */
        Words low = (Words)*(const s128 *)&D_006D2220.lo, high = (Words)D_006D2220.hi;
        c.lo = low;
        c.hi = high;
        func_00195F18(&c, origin, 1.0f);
        return;
    }
    c = D_006D2240;
    if (key == c) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D2278)) {
            func_0017D1F0(&self->state->items[index], self->state->model, args[3], atoi(args[4]), 0);
        } else if (!strcmp(args[2], D_006D2260)) {
            func_0017DA00(&self->state->items[index], 1);
            func_0017DA10(&self->state->items[index], atoff(args[3]));
            func_00239624(self->state->items[index].field);
        }
    }
}
