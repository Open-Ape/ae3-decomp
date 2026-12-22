/* matching device: enable VU0 registers for vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 provides (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline s128 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return (s128)__builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: read the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 Normalize(Vec v)
{
    /* matching device: keep the squared length in vf2. */
    register Vec d asm("vf2") = (Vec)Dot(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    Vec n = __builtin_mips5900_vmulf(15, v, q, d);
    /* matching device: keep the input alive so the result gets its own register. */
    asm("" : : "j"(v));
    return (s128)n;
}

static inline s128 Scale(Vec v, f32 s)
{
    Vec f = __builtin_mips5900_vpromotef(s);
    /* matching device: the product reuses the factor. */
    f = __builtin_mips5900_vmulbc(15, v, f, 1, f);
    return (s128)f;
}

static inline s128 Add(Vec a, Vec b)
{
    return (s128)__builtin_mips5900_vadd(15, a, b, a);
}

static inline s128 SetY(s128 v, f32 y)
{
    Words lo;
    /* matching device: insert the height above the low word. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

#include "mmi.h"

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 high)
{
    Vec r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * high;
}
#endif

static inline Vec Vertical(f32 height)
{
    Words xy, zw;
    /* matching device: form the two lane pairs in integer registers. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(0.0f));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the pending contact, its five quadwords and the action constructors. */
struct Name { s128 lo, hi; };
struct Hit {
    s128 direction, point;
    f32 power;
    s128 kind;
    u64 serial;
};
struct Source { u8 pad[0x30]; Vec position; };
struct Actor {
    u8 pad[4];
    void *owner;
    u8 pad08[8];
    f32 time, duration;
    s128 position, target, start;
    f32 heightTime, heightDuration;
    u8 pad58[4];
    f32 height, targetHeight, startHeight;
    u8 pad68[0xE0 - 0x68];
    s128 facing;
    u8 padF0[0x300 - 0xF0];
    u8 status[0x50];
    Source *source;
    Hit hit;
    s32 pending;
    s128 savedFacing;
    u8 sound[0x470 - 0x3D0];
    s32 flags;
    u8 pad474[9];
    u8 busy;
    u8 pad47E[0x48C - 0x47E];
    s32 state;
    u8 pad490[0x7D0 - 0x490];
    s32 delay;
    u8 pad7D4[0x840 - 0x7D4];
    s32 mode;
    u8 pad844[13];
    u8 special;
    u8 pad852[0x914 - 0x852];
    f32 timer;
};
struct StatePair { s32 first, second; };
struct Action {
    void (**vt)(Action *);
    s128 key;
    Actor *actor;
    s32 count;
    bool f28, f29, f2A;
    StatePair state;
    bool flag;
};
struct Effect { s32 (**vt)(Effect *); };
struct Manager { Effect *(**vt)(Manager *, s128); };
struct Record { u8 pad[0x14]; f32 chance; };

extern "C" {
extern u64 D_006A2F28;
extern u8 D_00698E48[];
extern const Name D_007104C0;
extern const s128 D_007104E0, D_007104F0, D_00710510, D_00710520;
extern const s128 D_00710530, D_00710540, D_00710550;
extern const StatePair D_00710500;
extern void (*D_006B3590[])(Action *);
/* matching device: address results and arguments are declared as pointers here. */
void *func_00208F2C(const Name *);
const s128 *func_00208CE8(void *, const Hit *);
Record *func_00208ECC(s128);
s128 func_0047DACC(s128, f32);
s32 func_00350784(void *);
Action *func_0033DF84(Actor *);
Action *func_00339D88(void *, u8, f32);
Action *func_0033ECE4(Actor *, u8);
s32 func_00350988();
s128 func_0033DCA4(Actor *);
Action *func_0033DEF0(Actor *, u8);
Action *func_0033DDE8(Actor *, Hit *, u8);
s32 func_00343800(Actor *);
Action *func_0033DD74(Actor *);
s32 func_003460EC(Actor *, Vec);
Action *func_0033DB70(Action *, f32);
/* matching device: the direction is passed in a2 although the callee does not read it. */
void func_00349134(void *, s32, s128, f32);
f32 func_0036F548(void *, f32, f32);
Manager *func_00221644();
}

static inline Action *NewReaction(Actor *actor, bool flag)
{
    Action *p = (Action *)operator new(sizeof(Action));
    p->key = D_007104F0;
    p->actor = actor;
    p->vt = D_006B3590;
    __builtin_memcpy(&p->state, &D_00710500, 8);
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->flag = flag;
    return p;
}

static inline s32 SoundFor(s32 status, Hit *hit, s128 key)
{
    if (status == 2)
        return 1;
    if (EQ128(hit->kind, D_00710540) || EQ128(key, D_00710550))
        return 1;
    if (status == 3)
        return 2;
    return status == 4 ? 3 : 0;
}

static inline s32 SoundFor2(s32 status, Hit *hit, s128 key)
{
    if (status == 2)
        return 1;
    if (EQ128(hit->kind, D_00710540))
        return 1;
    if (EQ128(key, D_00710550))
        return 1;
    if (status == 3)
        return 2;
    if (status == 4)
        return 3;
    return 0;
}

static inline s32 Pick(s32 s) { if (s == 3) return 2; return s == 4 ? 3 : 0; }
static inline s32 Pick3(s32 s) { switch (s) { case 3: return 2; case 4: return 3; } return 0; }
static inline s32 Pick4(s32 status, Hit *hit, s128 key) { return status == 2 ? 1 : (EQ128(hit->kind, D_00710540) || EQ128(key, D_00710550)) ? 1 : status == 3 ? 2 : status == 4 ? 3 : 0; }
static inline s32 Pick5(s32 status, Hit *hit, s128 key) { return (EQ128(hit->kind, D_00710540) || EQ128(key, D_00710550)) ? 1 : status == 3 ? 2 : status == 4 ? 3 : 0; }

extern "C" Action *func_0033D5B4(Action *self)
{
    Actor *actor = self->actor;
    if ((actor->pending ^ 1) != 0)
        return 0;
    Source *source = actor->source;
    if ((actor->state & 0x100) || actor->delay > 0 || actor->busy || (actor->mode ^ 15) == 0) {
        Hit empty;
        u64 serial = D_006A2F28++;
        empty.direction = 0;
        empty.point = 0;
        empty.power = 0.0f;
        empty.kind = 0;
        empty.serial = serial;
        actor->pending = 0;
        /* matching device: the cleared vectors are written before the contact is copied. */
        asm("" : "=r"(actor) : "0"(actor), "m"(empty.direction), "m"(empty.point), "m"(empty.kind));
        actor->source = 0;
        actor->hit = empty;
        return 0;
    }

    Name name = D_007104C0;
    Hit *hit = &actor->hit;
    s128 key = *func_00208CE8(func_00208F2C(&name), hit);
    if (EQ128(key, D_007104E0)) {
        s128 pos = SetY(actor->position, actor->height);
        s128 dir = Normalize((Vec)hit->direction);
        /* matching device: load the distance, then the zero height, before the vector work. */
        f32 distance = 3.0f;
        asm("" : : "r"(distance));
        f32 zero = 0.0f;
        register f32 ground asm("$f12") = zero;
        asm("" : : "f"(ground));
        s128 shift = Scale((Vec)dir, distance);
        s128 point = Add((Vec)pos, (Vec)shift);
        s128 flat = func_0047DACC(point, ground);
        actor->target = actor->start = actor->position = flat;
        actor->time = actor->duration = zero;
        f32 y = GetX((s128)__builtin_mips5900_prot3w((Words)point));
        actor->targetHeight = actor->startHeight = actor->height = y;
        actor->heightTime = actor->heightDuration = zero;
    }

    Record *record = func_00208ECC(actor->hit.kind);
    f32 power = actor->hit.power;
    f32 volume = 1.0f;
    /* matching device: make s2 the common result of the reaction branches. */
#ifdef VERSION_SCPS_15096
    /* matching device: keep the key in s3. */
    register s128 held asm("s3") = key;
    asm("" : "=r"(key) : "0"(held));
    Action *next = 0;
#else
    register Action *next asm("s2") = 0;
#endif
    if (func_00350784(actor->status)) {
        next = func_0033DF84(actor);
        actor->savedFacing = actor->facing;
    } else if (actor->special) {
        next = func_00339D88(actor->owner, 1, -1.0f);
    } else if (actor->mode == 23 && power < 20.0f) {
        next = func_0033ECE4(actor, 1);
    } else if (power == 0.0f) {
        if (actor->mode != 27) {
            if (actor->mode != 28) {
                bool flag = func_00350988() != 0;
                if (flag || GetX(Dot((Vec)actor->facing, (Vec)func_0033DCA4(actor))) > 0.0f)
                    next = NewReaction(actor, flag);
                else
                    next = func_0033DEF0(actor, 1);
            }
        }
        power = 0.0f;
    } else if (power >= 20.0f || EQ128(key, D_00710510) || EQ128(key, D_00710520)) {
        next = func_0033DDE8(actor, hit, 0);
    } else {
        if (func_00343800(actor) || actor->mode == 12) {
            volume = 0.75f;
            next = func_0033DDE8(actor, hit, 1);
        } else {
            volume = 0.75f;
            next = func_0033DD74(actor);
        }
    }

    if (next && power > 0.0f) {
        if (source)
            func_003460EC(actor, (Vec)Add(source->position, Vertical(8.0f)));
        Action *replacement = func_0033DB70(self, power);
        if (replacement) {
            Action *old = next;
            next = replacement;
            old->vt[1](old);
#ifdef VERSION_SCPS_15096
        } else if (!(actor->flags & 0x80) && Random(100.0f) < record->chance) {
#else
        } else if (!(actor->flags & 0x80) && func_0036F548(D_00698E48, 0.0f, 100.0f) < record->chance) {
#endif
            Manager *manager = func_00221644();
            Effect *effect = manager->vt[2](manager, D_00710530);
            effect->vt[8](effect);
        }

        s32 status = func_00350784(actor->status);
        /* matching device: one conditional expression, with 3 loaded before it is compared. */
        s32 sound;
        sound = status == 2 ? 1
            : (EQ128(hit->kind, D_00710540) || EQ128(key, D_00710550)) ? 1
            : (sound = 3, status == 3) ? 2
            : status == 4 ? sound : 0;
        func_00349134(actor->sound, sound, hit->direction, volume);
        self->actor->timer = 0.3f;
    }
    return next;
}
