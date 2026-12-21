#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations, with one in vf0.w. */
register Vec unit asm("vf0");

struct Name {
    s128 lo, hi;
    static inline s32 IsZero(s128 part)
    {
        Words eq = __builtin_mips5900_pceqw((Words)part, (Words)(s128)0);
        s32 flag;
        /* matching device: reduce the four equality lanes to one flag. */
        asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(eq));
        return flag;
    }
};
struct Option { const char *name, *value; };
struct Spawned;
struct SpawnOps {
    void *unused[2];
    void (*configure)(Spawned *, s32, const Option *);
    void *unusedC;
    void (*setOwner)(Spawned *, void *);
    void *(*getOwner)(Spawned *);
    void *unused18;
    void (*start)(Spawned *);
    void *unused20[3];
    void *(*getModel)(Spawned *);
};
struct Spawned { SpawnOps *ops; };
struct SpawnObject;
struct SpawnObjectOps {
    void *unused[2];
    Spawned *(*lookup)(SpawnObject *, s128);
};
struct SpawnObject { SpawnObjectOps *ops; };

/* Inferred from position reads, name lookups and the per-point update loop. */
struct Point {
    u8 pad[0x20];
    Vec position;
    u8 pad30[0x24];
    s32 count;
    u8 pad58[4];
    char (*tags)[32];
};
struct SpawnSettings {
    u8 pad[0x64];
    f32 radius;
    u8 pad68[8];
    f32 parameter, delay;
    s32 repeat;
    u8 pad7C[0x34];
    s32 gated;
};
struct Gate {
    u8 pad[0x10];
    s32 state;
    u8 pad14[0x1C];
};
struct Switch { u8 pad[4]; u8 enabled; };
struct PointSpawner {
    u8 pad[4];
    SpawnSettings *settings;
    u8 owner[8];
    Point **points;
    s32 count;
    f32 *cooldowns;
    Gate *gates;
    Gate fallback;
    Name type;
    u8 pad70[0x30];
    s32 mode;
    Switch *control;
    u8 padA8[8];
    s128 position;
    Vec target;
    f32 timer;
    s32 previous, limit, spawned;
    f32 interval, delay;
    s32 selected;
    u8 enabled;
    bool hasEmptyType() const { return Name::IsZero(type.lo) && Name::IsZero(type.hi); }
};
struct Transform { Vec rows[4]; };
struct SpawnFrame {
    Name target;
    union { char text[32]; Name key; };
    char *parts[8];
    union { Name name; char buffer[32]; };
    Option parameter;
    Name value;
    Option tag;
    u8 padB8[8];
    s32 test, check;
};

extern "C" {
extern f32 D_00635488;
extern void *D_0064943C, *D_00649D60;
extern u8 D_00698E48[];
extern const char D_006CFE60[], D_006CFE70[];
extern const Name D_006CFDC0, D_006CFE30;
extern const s128 D_006CFDE0;
extern const Option D_0063DB08, D_0063DB10, D_006CFE20;
extern const char *D_006CFE58;
s32 func_00183E74(PointSpawner *);
void func_0017DED0(Gate *);
void func_0017DBA4(Gate *, f32);
Transform *func_00221644();
bool func_00254304(void *, Vec, s32 *);
char *strcpy(char *, const char *);
s32 strcmp(const char *, const char *);
s32 func_00187E30(char *, char **, s32);
void func_0035AB88(Name *, const char *);
Point *func_0027240C(void *, const Name &);
f32 func_0036F548(void *, f32, f32);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);
SpawnObject *func_00180F28(const Name &, const Name &, s32, Vec, Vec, Vec);
s32 snprintf(char *, u32, const char *, ...);
void *func_00271710();
void func_003714F4(void *, const Name &, const Name &);
void func_0027651C(void *, s32);
}

static inline Vec SumSquares(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 DistanceSquared(Vec point, Vec origin)
{
    Vec delta = __builtin_mips5900_vsub(15, point, origin, point);
    Vec sum = SumSquares(delta);
    f32 distance;
    /* matching device: extract the low word of the VU result. */
    asm("sll %0,%1,0" : "=r"(distance) : "r"(sum));
    return distance;
}

static inline Vec Horizontal(Vec v)
{
    Words xy;
    /* matching device: zero the Y lane without spilling the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    Vec flat = (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
    Vec d = SumSquares(flat);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, flat, inv, d);
}

static inline Vec ClearW(Vec v)
{
    Words zw;
    /* matching device: pack Z and zero into the high pair. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Words Pack(f32 x, f32 y)
{
    Words p;
    /* matching device: gather two scalar lanes before the final pack. */
    asm("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline bool Candidate(Vec p, f32 distance, f32 best, s32 *out)
{
    return func_00254304(D_0064943C, ClearW(p), out) && distance < best && distance < 640000.0f;
}

static inline bool Rejected(Vec point, s32 *out)
{
    return !func_00254304(D_0064943C, ClearW(point), out);
}

extern "C" void func_00183678(PointSpawner *self)
{
    SpawnFrame frame;
    s32 active = func_00183E74(self);
    if (active < self->previous) {
        SpawnSettings *settings = self->settings;
        /* matching device: form the destination before testing the settings pointer. */
        register f32 *delay asm("t6") = &self->delay;
        *delay = settings ? settings->delay : 0.0f;
    }
    self->previous = active;
    func_0017DED0(&self->fallback);
    for (s32 i = 0; i < self->count; ++i) {
        func_0017DED0(&self->gates[i]);
        self->cooldowns[i] -= D_00635488;
        if (self->cooldowns[i] < 0.0f)
            self->cooldowns[i] = 0.0f;
    }
    if (!self->enabled || (self->control && !self->control->enabled) || active >= self->limit)
        return;
    self->delay -= D_00635488;
    if (self->delay > 0.0f)
        return;

    /* Both scans start at the largest finite EE float, with all 31 magnitude bits set. */
    s32 index = -1;
    Vec origin = func_00221644()->rows[3];
    if (self->settings) {
        if (self->selected < 0) {
            f32 best = 6.8056469e38f;
            for (s32 i = 0; i < self->count; ++i) {
                if (self->cooldowns[i] > 0.0f)
                    continue;
                Vec point = self->points[i]->position;
                f32 distance = DistanceSquared(point, origin);
                if (Candidate(point, distance, best, &frame.test)) {
                    best = distance;
                    self->selected = i;
                }
            }
        }
        if (self->selected < 0)
            return;
        index = self->selected;
        self->timer -= D_00635488;
        if (self->timer > 0.0f)
            return;
        if (self->settings->gated) {
            Gate *gate = self->count ? &self->gates[index] : &self->fallback;
            func_0017DBA4(gate, 1.0f);
            if (gate->state != 2)
                return;
        }
        self->timer = self->interval;
        if (!self->settings->repeat && self->spawned)
            return;
        self->selected = -1;
    } else {
        /* matching device: carry the count in t6 through the distance scan. */
        register s32 count asm("t6") = self->count;
        f32 best = 6.8056469e38f;
        for (s32 i = 0; i < count; ++i) {
            if (self->cooldowns[i] > 0.0f)
                continue;
            f32 d = DistanceSquared(self->points[i]->position, origin);
            if (d < best && d > 6400.0f && d < 640000.0f) {
                best = d;
                index = i;
            }
        }
        if (index < 0)
            return;
        Vec point = self->points[index]->position;
        if (Rejected(point, &frame.check))
            return;
        self->cooldowns[index] = 5.0f;
    }

    if (self->hasEmptyType())
        return;
    if (self->count) {
        self->position = (s128)self->points[index]->position;
        for (s32 j = 0; j < self->points[index]->count; ++j) {
            strcpy(frame.text, self->points[index]->tags[j]);
            if (!frame.text[0] || func_00187E30(frame.text, frame.parts, 8) < 2 ||
                strcmp(frame.parts[0], D_006CFE60) != 0)
                continue;
            func_0035AB88(&frame.name, frame.parts[1]);
            Vec target = func_0027240C(D_00649D60, frame.name)->position;
            if (self->settings) {
                f32 limit = self->settings->radius;
                /* The first draw advances the generator. The radius comes from settings. */
                func_0036F548(D_00698E48, 0.0f, limit);
                f32 radius = self->settings->radius;
                f32 angle = func_0036F548(D_00698E48, 0.0f, 6.2831855f);
                f32 x = func_0036DBF4(angle);
                f32 z = func_0036DA14(angle);
                Vec dir = (Vec)__builtin_mips5900_ppacw(Pack(z, 0.0f), Pack(x, 0.0f));
                Vec offset = __builtin_mips5900_vmulf(15, dir, radius, dir);
                /* matching device: reuse vf1 for the sum of target and offset. */
                register Vec result asm("vf1") = __builtin_mips5900_vadd(15, target, offset, offset);
                /* matching device: keep the sum in vf1 until the transfer to s3. */
                asm("" : "+j"(result));
                target = result;
            }
            self->target = target;
            func_0035AB88(&frame.name, frame.parts[1]);
            frame.target = frame.name;
            break;
        }
    }

    Words xy = Pack(1.0f, 1.0f);
    Words zw = Pack(1.0f, 0.0f);
    Vec scale = (Vec)__builtin_mips5900_ppacw(zw, xy);
    Vec position = (Vec)self->position;
    Vec direction = Horizontal(__builtin_mips5900_vsub(15, origin, position, origin));
    frame.name = D_006CFDC0;
    SpawnObject *obj = func_00180F28(frame.name, self->type, 0, position, direction, scale);
    Spawned *effect = obj->ops->lookup(obj, D_006CFDE0);
    effect->ops->setOwner(effect, self->owner);
    switch (self->mode) {
    /* matching device: retain the explicit idle case in the mode dispatch. */
    case 0:
        break;
    case 1:
        effect->ops->configure(effect, 2, &D_0063DB08);
        break;
    case 2: {
        effect->ops->configure(effect, 2, &D_0063DB10);
        frame.parameter = D_006CFE20;
        f32 parameter = self->settings ? self->settings->parameter : 0.0f;
        snprintf(frame.buffer, sizeof(frame.buffer), D_006CFE70, parameter);
        frame.parameter.value = frame.buffer;
        effect->ops->configure(effect, 2, &frame.parameter);
        void *table = func_00271710();
        frame.key = D_006CFE30;
        frame.value.lo = (s128)self->target;
        frame.value.hi = 0;
        func_003714F4(table, frame.key, frame.value);
        if (self->count) {
            /* Point mode expects a target tag in the selected point. */
            frame.tag.name = D_006CFE58;
            frame.tag.value = (const char *)&frame.target;
            effect->ops->configure(effect, 2, &frame.tag);
        }
        break;
    }
    }
    effect->ops->start(effect);
    if (!self->settings)
        func_0027651C(effect->ops->getModel(effect), 0);
    ++self->spawned;
}
