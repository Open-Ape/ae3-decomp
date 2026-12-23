/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/ButtonEntity.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix { union { s128 row[4]; Vec v[4]; }; };

struct Name { Words lo, hi; };
struct Model { u8 pad[0x30]; u8 active; };
extern const char D_00716BD0[], D_00716BE0[];
extern s32 D_0064991C;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern "C" {
void func_005C86B8(ButtonEntity *);
void Octaword_fromText(Name *, const char *);
s32 MessagePipe_take(void *, Name *);
Matrix *func_0037A1CC(void *);
Matrix *func_0037FF04(void *);
Entity *entities_find_0020B150(const Name *);
/* matching device: the argument is a name record here; the definition takes its characters. */
Words func_0035A17C(Name *);
s32 func_00267F8C(void *, Matrix *);
Words func_0037A948();
void func_00379150(Words, Words, Words);
void func_00285774(s32, Vec, f32, ButtonEntity *, s32);
void *func_00268A50(void *);
s32 func_002460A0(void *, ButtonEntity *);
void *func_002689F8(void *);
s32 func_00285C44(void *, ButtonEntity *, s32, s32);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
void func_002478EC(void *);
void func_00248AF4(void *, s32);
void func_00248B10(void *, s32);
void func_00247C1C(void *, Matrix *, Words, s32);
void func_00441F40(Matrix *);
/* matching device: declared without its result, which is unused here. */
void func_00441F70(Matrix *, Matrix *, Matrix *);
Vec func_0044BD3C(f32, f32, f32, f32);

static inline s32 emptyHalf(Words value)
{
    Words eq = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    /* matching device: narrow all four equality results into a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

static inline void scale(Matrix &copy, Matrix &m, Vec s)
{
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    Vec y = __builtin_mips5900_vsub(13, s, s, s);
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec w = unit;
    m.v[0] = x;
    m.v[1] = y;
    m.v[2] = z;
    m.v[3] = w;
    copy.v[0] = m.v[0];
    copy.v[1] = m.v[1];
    copy.v[2] = m.v[2];
    copy.v[3] = m.v[3];
}

/* matching device: the two half packs are asm ppacw so they keep their order. */
static inline Words MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Vec originRows(const Matrix &m, Vec self)
{
    /* matching device: hold the four rows in the registers used by the original. */
    register Vec x asm("vf6") = m.v[0];
    register Vec y asm("vf3") = m.v[1];
    register Vec z asm("vf4") = m.v[2];
    register Vec w asm("vf5") = m.v[3];
    Vec t, u;
    t = __builtin_mips5900_vmulbc(15, x, self, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, self, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, self, 4, t);
    u = __builtin_mips5900_vmaddbc(15, t, w, self, 8, t);
    return u;
}
static inline Vec origin(Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.v[0], unit, 1, m.v[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[1], unit, 2, m.v[1]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[2], unit, 4, m.v[2]);
    return __builtin_mips5900_vmaddbc(15, a, m.v[3], unit, 8, m.v[3]);
}

static inline s32 equalHalf(Words a, Words b)
{
    Words eq = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: narrow all four equality results into a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}
static inline bool named(ButtonEntity *self, const Name &b)
{
    bool result = false;
    if (equalHalf((Words)self->name.lo, b.lo)) result = equalHalf((Words)self->name.hi, b.hi);
    return result;
}
static inline bool keyless(ButtonEntity *self)
{
    bool result = false;
    if (emptyHalf((Words)self->settings.parent.lo)) result = emptyHalf((Words)self->settings.parent.hi);
    return result;
}
static inline bool blocked(ButtonEntity *self)
{
    if (self->settings.once == 1 && self->settings.on == 1) return true;
    return false;
}
static inline bool otherName(ButtonEntity *self, const Name &b) { return !named(self, b); }
static inline f32 xcoord(Words v)
{
    f32 x;
    /* matching device: extract the low word of the packed position. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline bool leftOf(Words a, Words b)
{
    f32 y = xcoord(b);
    f32 x = xcoord(a);
    if (y > x) return true;
    return false;
}
void ButtonEntity_preDraw(ButtonEntity *self)
{
    Name unused, name;
    Matrix m, from, zero, scratch;
    self->touched = self->hit = 0;
    self->trigger.on = self->trigger.next;
    if (!self->hidden) func_005C86B8(self);
    Octaword_fromText(&name, D_00716BD0);
    if (MessagePipe_take(self->messages, &name))
        self->hidden = 1;
    if (self->enabled && !self->hidden) {
        Octaword_fromText(&name, D_00716BE0);
        if (named(self, name)) {
            Words target = func_0037A948();
            if (leftOf((Words &)self->transform.position, target) && !blocked(self)) {
                Vec offset = (Vec)MakeVec4(10,0,0,0);
                func_00285774(4, (Vec)__builtin_mips5900_vadd(15,self->position,offset,self->position), 4, self, 0);
            }
        } else {
            s32 alarm = 0;
            if (!blocked(self)) {
                if (!self->settings.playerOnly)
                    alarm = 1;
                else {
                    if (!self->trigger.on) {
                        if (D_0064991C == 5) alarm = 1;
                    } else
                        alarm = 0;
                }
            }
            if (alarm) {
                f32 height = 0;
                if (self->settings.lever) height = 7;
                Vec offset = (Vec)MakeVec4(0, height, 0, 0);
                func_00285774(4, (Vec)__builtin_mips5900_vadd(15,self->position,offset,self->position), 10, self, 0);
            }
        }
    }
    if (!self->motion) {
        func_00441F40(&m);
        const Name *key = (const Name *)&self->settings.parent;
        if (keyless(self)) {
            Matrix *other = func_0037A1CC(&self->local);
            func_00441F70(&m, func_0037A1CC(&self->transform), other);
        } else {
            Entity *entry = entities_find_0020B150(key);
            if (entry) {
                func_00441F40(&from);
                /* matching device: the result goes through a word and only its low byte is tested. */
                s32 found = entry->getMatrix((u128)func_0035A17C((Name *)&self->settings.parentPoint), &from);
                if ((u8)found)
                    func_00441F70(&m, &from, func_0037A1CC(&self->local));
                else {
                    func_00441F40(&scratch);
                    scale(zero, scratch, func_0044BD3C(0, 0, 0, 0));
                    m.v[0] = zero.v[0];
                    m.v[1] = zero.v[1];
                    m.v[2] = zero.v[2];
                    m.v[3] = zero.v[3];
                }
            }
        }
        func_00267F8C(self->model, &m);
        if (self->secondModel) func_00267F8C(self->secondModel, &m);
        if (self->thirdModel) func_00267F8C(self->thirdModel, &m);
        Words pos = (Words)originRows(m, unit);
        Words color = MakeVec4(1, 0, 0, 1);
        self->position = (Vec)pos;
        func_00379150(func_0037A948(), pos, color);
    } else {
        func_00441F40(&scratch);
        Matrix *other = func_0037A1CC(&self->local);
        func_00441F70(&scratch, func_0037FF04(self->motion), other);
        func_00267F8C(self->model, &scratch);
        if (self->secondModel) func_00267F8C(self->secondModel, &scratch);
        self->position = origin(scratch);
    }
    if (!self->hidden) ((Model *)self->model)->active = self->f450 != 1;
    else ((Model *)self->model)->active = 0;
    if (self->secondModel) {
        if (!self->hidden) ((Model *)self->secondModel)->active = self->f450 != 1;
        else ((Model *)self->secondModel)->active = 0;
    }
    if (!self->f450 && !self->hidden) {
        Octaword_fromText(&name, D_00716BE0);
        if (otherName(self, name)) {
            func_002460A0(func_00268A50(self->model), self);
            if (self->enabled)
                func_00285C44(func_002689F8(self->model), self, -1, 0);
        }
        if (self->settings.lever) {
            if (self->secondModel) func_002460A0(func_00268A50(self->secondModel), self);
            if (self->thirdModel) {
                func_002460A0(func_00268A50(self->thirdModel), self);
                func_00285C44(func_002689F8(self->thirdModel), self, -1, 0);
            }
        }
        if (self->secondModel) {
            func_002460A0(func_00268A50(self->secondModel), self);
            if (!blocked(self)) {
                if (self->enabled) func_00285C44(func_002689F8(self->secondModel), self, -1, 0);
                if (isDebugDisplayOn() && self->enabled) func_00285C7C(func_002689F8(self->secondModel), -1);
            }
        }
    }
    if (isDebugDisplayOn()) {
        if (!D_0072C6C8) {
            func_002478EC(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        u8 *log = D_0072C6E0;
        func_00248AF4(log, 1);
        func_00248B10(log, 1);
        Words color = self->trigger.on ? MakeVec4(1,0,0,1) : MakeVec4(0,0,1,1);
        func_00247C1C(log, func_0037A1CC(&self->transform), color, 0);
    }
}
}
