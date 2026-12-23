/* matching device: enable VU0 registers for vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 provides (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: read the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec SetY(s128 v, f32 y)
{
    Words lo;
    /* matching device: insert the height above the low word. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, b);
}

static inline s128 Packed(Vec v) { return (s128)v; }

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Lift(f32 y)
{
    Words lo;
    /* matching device: place the height above a zero low word. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"((s128)0));
    Pair hi = __builtin_mips5900_pcpyud((Pair)(s128)0, (Pair)(s128)0);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

struct Matrix {
    Vec x, y, z, w;
};

static inline Vec Scale(Vec v, f32 s)
{
    return __builtin_mips5900_vmulf(15, v, s, v);
}

static inline f32 Length(Vec v)
{
    return __builtin_sqrtf(GetX(Dot(v, v)));
}

static inline f32 GetY(Vec v)
{
    return GetX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline f32 GetZ(Vec v)
{
    return GetX((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0));
}

static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four floats without going through memory. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}
static inline Vec Vertical(f32 y, f32 zero = 0.0f) { return vec(zero, y, zero, zero); }

/* Inferred from target queries, an eight-entry history and three joint settings. */
struct Name { s128 a, b; };
struct View { s32 pad; void *camera; };
struct Target {
    s32 (**vt)(Target *, s128, Matrix *);
    u8 pad04[0x2C];
    Vec position;
    u8 pad40[8];
    s32 kind;
};
struct Entry {
    u8 pad[0x10];
    s128 primary, secondary;
    u8 pad30[0x40];
    s32 kind;
};
struct Entries {
    u8 pad[4];
    Entry **data;
    s32 count;
    u8 pad0C[0x10];
    s32 current;
};
struct Hit { Target *target; s32 part; };
/* matching device: pointer types of this caller. */
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    bool active;
};
struct History {
    u16 ids[8];
    s32 cursor;
};
struct Joint {
    const char *name;
    s32 pad;
    f32 weight, rate, limit;
};
struct Pose {
    u8 pad[0x20];
    s128 point;
    Joint spine, upper, head;
};
struct Emotion { s32 pad, id; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x210 - 0x60];
    s128 velocity;
    u8 pad220[0x2C];
    f32 verticalSpeed;
    u8 pad250[0x2E4 - 0x250];
    Pose *pose;
    Emotion emotion;
    u8 pad2F0[0x40C - 0x2F0];
    Entries *entries;
    u8 pad410[0x50];
    f32 elapsed;
    u8 pad464[0x18];
    u8 locked, busy;
    u8 pad47E[0xE];
    s32 state;
    u8 pad490[0x540 - 0x490];
    Vec origin;
    u8 pad550[0x850 - 0x550];
    u8 solo;
    u8 pad851[0x8A0 - 0x851];
    History history;
    f32 timer;
    s32 flags;
    f32 hold, scale;
    u8 pad8C4[4];
    f32 score;
    s128 point;

    Vec Position() const { return SetY(position, height); }
    Vec Velocity() const { return SetY(velocity, verticalSpeed); }
};

extern "C" {
/* matching device: the caller uses the result through its own type. */
void *func_0020BA94();
void *func_0032176C();
/* matching device: pointer types of this caller. */
s32 func_003439A0(Actor *, s32);
/* matching device: the caller uses the result through its own type. */
Target *func_00352868(Entry *);
/* matching device: pointer types of this caller. */
s32 func_00343800(Actor *);
/* matching device: argument types as this caller passes them. */
void func_0028552C(HitList *, Vec, f32, Target *, s32) throw();
/* The callee compares the low half of the target address. */
/* matching device: argument types as this caller passes them. */
s32 func_005AFE7C(History *, Target *);
/* matching device: the caller uses the result through its own type. */
const Matrix *func_003BAF48(void *);
/* matching device: the caller uses the result through its own type. */
Target *func_003391EC();
/* matching device: pointer types of this caller. */
void func_00441F40(Matrix *);
/* matching device: argument types as this caller passes them. */
s32 func_003460EC(Actor *, s128);
/* matching device: pointer types of this caller. */
void func_00332428(Emotion *, s32);
s32 func_00350970();
void Octaword_fromText(Name *, const char *);
/* matching device: the caller uses the result through its own type. */
void func_00165578(u16 *, const Name *, s128);
/* matching device: pointer types of this caller. */
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_003627D4(s32, s32);
extern View *D_0064943C;
extern Target *D_00697CF0;
extern const s128 D_00711590;
extern const char D_007115A0[], D_00711360[], D_00711340[], D_007115B0[], D_007115D0[];
}

/* matching device: abs.s written directly for the distance and lane tests. */
static inline f32 fabs2(f32 v) { f32 r; asm("abs.s %0,%1" : "=f"(r) : "f"(v)); return r; }
static inline f32 GetAbsY(Vec v) { f32 x = GetX((Vec)__builtin_mips5900_prot3w((Words)v)); return fabs2(x); }
/* matching device: moves the lane through an integer register before the compare. */
static inline f32 GetYi(Vec v) { union { s32 i; f32 f; } u; asm("sll %0,%1,0" : "=r"(u.i) : "r"(__builtin_mips5900_prot3w((Words)v))); return u.f; }

static inline void Copy(Matrix &dst, const Matrix &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
}

struct Copied : Matrix {
    Copied() {}
    Copied(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
static inline Vec Project(const Matrix &m, Matrix &view, Matrix &copy, Vec q)
{
    /* matching device: keep the projected point in vf2. */
    register Vec p asm("vf2") = q;
    Vec v = m.x;
    copy.x = v;
    view.x = v;
    Vec r = __builtin_mips5900_vmulbc(15, v, p, 1, p);
    v = m.y;
    copy.y = v;
    view.y = v;
    r = __builtin_mips5900_vmaddbc(15, r, v, p, 2, r);
    v = m.z;
    copy.z = v;
    view.z = v;
    r = __builtin_mips5900_vmaddbc(15, r, v, p, 4, r);
    v = m.w;
    copy.w = v;
    view.w = v;
    p = __builtin_mips5900_vmaddbc(15, r, v, unit, 8, r);
    return p;
}

static inline bool IsNew(History *history, Target *target)
{
    return func_005AFE7C(history, target) != 0;
}

extern "C" void func_00345838(Actor *self)
{
    if (func_0020BA94() == func_0032176C()) {
        self->timer = 0.0f;
        return;
    }

    Vec position = self->Position();
    s32 enabled = self->flags != 0;
    self->score = -1.0f;
    s32 acquired = 0;
    s32 allow = 0;
    if (enabled && Length(self->Velocity()) < 4.0f &&
        (!func_003439A0(self, 2) || self->solo)) {
        if (!(self->state & 0x1000))
            allow = 1;
    }

    s32 notify = 0;
    Target *target = 0;
    s128 point = 0;
    if (enabled && self->locked) {
        Entries *entries = self->entries;
        if (entries->count > 0) {
            Entry *entry = entries->data[entries->current];
            if (entry) {
                Target *current = func_00352868(entry);
                if (current) {
                    if (entry->kind == 17)
                        point = entry->primary;
                    else if (entry->kind == 16 || func_00343800(self))
                        point = entry->primary;
                    else
                        point = entry->secondary;
                    target = current;
                }
            }
        }
    }

    HitList hits;
    Matrix view, copy;
    if (enabled && !target) {
        func_0028552C(&hits, position, 60.0f, 0, 8);
        for (s32 i = 0; i < hits.count;) {
            Target *candidate = hits.data[i++].target;
            point = (s128)candidate->position;
            Vec delta = Sub((Vec)point, (Vec)position);
            if (fabs2(GetY(delta)) > 40.0f || candidate->kind != 3)
                continue;
            point = Packed(Add((Vec)point, Lift(8.0f)));
            if (IsNew(&self->history, candidate)) {
                const Matrix *camera = func_003BAF48(D_0064943C->camera);
                Vec projected = Project(*camera, view, copy, (Vec)point);
                f32 depth = GetZ(projected);
                if (depth != 0.0f) {
                    f32 x = GetX(projected) / depth;
                    f32 y = GetY(projected) / depth;
                    if (depth < 0.0f || x < -0.5f || x > 0.5f || y < -0.5f || y > 0.5f)
                        notify = 1;
                }
            }
            target = candidate;
            break;
        }
        func_0044BE94(&hits);
    }
    if (enabled && !target) {
        Target *other = func_003391EC();
        if (other) {
            f32 distance = Length(Sub(other->position, self->Position()));
            if (8.0f < distance && distance < 70.0f) {
                point = (s128)other->position;
                target = other;
            }
        }
    }
    if (enabled && !target) {
        func_0028552C(&hits, position, 30.0f, 0, 4);
        for (s32 i = 0; i < hits.count;) {
            Target *candidate = hits.data[i++].target;
            if (candidate == D_00697CF0)
                continue;
            point = (s128)candidate->position;
            if (candidate->kind != 5)
                continue;
            s32 fresh = func_005AFE7C(&self->history, candidate);
            if (fresh && !allow)
                continue;
            func_00441F40(&view);
            if ((u8)candidate->vt[3](candidate, D_00711590, &view))
                point = Packed(Add(view.w, Vertical(3.0f)));
            else
                point = Packed(Add((Vec)point, Vertical(10.0f)));
            notify = fresh;
            target = candidate;
            break;
        }
        func_0044BE94(&hits);
    }

    if (target) {
        acquired = func_003460EC(self, point) != 0;
        self->timer = 0.0f;
    } else if (self->busy) {
        self->timer = 0.0f;
    } else {
        self->timer += self->elapsed;
        if (self->timer >= 5.0f) {
            History *history = &self->history;
            for (s32 i = 0; i < 8; ++i)
                history->ids[i] = 0x7131;
            history->cursor = 0;
        }
    }

    s32 active = acquired > 0 || self->hold > 0.0f;
    Pose *pose = self->pose;
    pose->point = self->point;
    f32 weight = 1.0f;
    f32 scale = self->scale;
    s32 upper = (self->flags >> 1) & 1;
    f32 rate = active && upper ? 0.1f : -0.2f;
    rate *= scale;
    pose->spine.name = D_007115A0;
    pose->spine.weight = 0.2f;
    pose->spine.rate = rate * 0.5f;
    f32 zero = 0.0f;
    pose->spine.limit = zero;
    pose->upper.name = D_00711360;
    pose->upper.weight = 0.3f;
    pose->upper.rate = rate;
    pose->upper.limit = 1.3f;
    if (upper)
        weight = 0.5f;

    f32 headRate;
    bool look = active && (self->flags & 1);
    if (look) {
        headRate = 0.06f;
        if (notify) {
            func_00332428(&self->emotion, 11);
            Vec offset;
            if (!func_00350970())
                offset = Vertical(-3.0f);
            else
                offset = Vertical(-6.0f);
            Vec shift = Scale((Vec)point, 0.1f);
            Vec origin = Add(Add(Scale(self->origin, 0.9f), shift), offset);
            u16 handle[2];
            Name effect, sound;
            Octaword_fromText(&effect, D_007115B0);
            Vec step = Scale(Scale(self->Velocity(), self->elapsed), 6.0f);
            func_00165578(handle, &effect, Packed(Add(origin, step)));
            Octaword_fromText(&sound, D_007115D0);
            func_003627D4(func_0036252C(&sound, self->point, 64, 64, 0, 0, 0, 0.6f), 0x2000);
        }
        History *history = &self->history;
        if (IsNew(history, target)) {
            history->ids[history->cursor] = (u16)(u32)target;
            self->history.cursor = (self->history.cursor + 1) % 8;
        }
    } else {
        headRate = -0.04f;
        if (pose->head.rate > zero) {
            Emotion *e = &self->emotion;
            if (self->emotion.id == 0)
                func_00332428(e, 1);
            else if (self->emotion.id == 1)
                func_00332428(e, 1);
        }
    }
    pose->head.name = D_00711340;
    pose->head.weight = weight;
    pose->head.rate = headRate * scale;
    pose->head.limit = 2.0f;
}
