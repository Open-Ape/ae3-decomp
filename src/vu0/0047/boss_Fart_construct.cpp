#include "game/entity/boss_bossBase.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline s128 pair(f32 a, f32 b)
{
    s128 r;
    /* matching device: pair two scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a));
    return r;
}

static inline s128 join(s128 xy, s128 zw) { return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy); }

/* The compiler converts between the two 128-bit modes only through a variable. */
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline s128 &Bits(simd::Vector &v) { return *(s128 *)&v; }

struct Name { s128 lo, hi; };
struct Part { u8 pad[0xE0]; };
struct Entry { u8 pad[0x60]; s32 value; };

extern "C" {
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
void func_0010D3DC(void *);
void func_00443490(void *);
void func_00108EB0(void *);
s32 func_001C2298();
void *func_00246F88(const void *, s32);
s32 func_0010B1AC();
Entry *func_001C2230(void *, s32);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D098(void *, f32);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
void func_0010CD14(void *);
extern const char D_006BF720[], D_006BE320[];
extern u8 boss_Fart_vtable[], D_006A3390[], D_006BEB58[];
}

/* Moves a point from its start to a target. */
struct Mover {
    u8 pad[0x10];
    s128 position;
    f32 duration;
    u8 gap[12];
    s128 target;
    s128 velocity;
};

/* Moves a scalar between two values. */
struct Tween {
    void *table;
    f32 duration, from, to, speed;
};

/* Inferred from the member constructors, the effect calls and the two interpolations. */
struct boss_Fart : boss_bossBase {
    void *owner;
    u8 active, visible;
    u8 gap12A[2];
    f32 size, unused130, elapsed, angle;
    s32 power;
    Part part;
    Mover mover;
    Tween tween;
    u8 gap284[12];
    u8 record[0x10];

    boss_Fart();
};

static inline void append(boss_Fart *p, void *member)
{
    void **members = p->parts;
    s32 n = p->partCount;
    members[n] = member;
    p->partCount = n + 1;
}

static inline void move(boss_Fart *p, s128 from, s128 to, f32 time, f32 rate)
{
    p->mover.position = from;
    p->mover.duration = time;
    p->mover.target = to;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)to, (Vec)from, (Vec)to);
    p->mover.velocity = bits(scale(delta, rate));
}

static inline void init(boss_Fart *p)
{
    p->tween.table = D_006A3390;
    p->tween.duration = 0;
    p->tween.from = 0;
    p->tween.to = 0;
    p->tween.speed = 0;
}

static inline void fade(boss_Fart *p, f32 a, f32 b, f32 time)
{
    p->tween.duration = time;
    p->tween.from = a;
    p->tween.to = b;
    p->tween.speed = b - a;
}

extern "C" void boss_Fart_construct(boss_Fart *p, s128 position, s128 direction, void *owner, f32 size)
{
    /* The zero pair serves the initial position and the offset below. */
    s128 zero = pair(0, 0);
    boss_bossBase_construct_base(p, Octaword_fromText(D_006BF720), join(zero, zero), 6);
    *(void **)p = boss_Fart_vtable;
    func_0010D3DC(&p->part);
    func_00443490(&p->mover);
    /* matching device: keep the member address apart from the direct stores, for the member list below. */
    Tween *tween = &p->tween;
    init(p);
    func_00108EB0(p->record);
    Bits(p->origin) = position;
    Bits(p->direction) = direction;
    p->owner = owner;
    p->size = size;
    void *group = func_00246F88(D_006BEB58, func_001C2298());
    p->power = func_001C2230(group, func_0010B1AC())->value;
    func_0010D13C(&p->part, p, D_006BE320, 0, 0x70);
    func_0010D098(&p->part, p->size);
    append(p, &p->mover);
    append(p, tween);
    func_0010D080(&p->part, Bits(p->origin));
    func_0010D0BC(&p->part, Bits(p->direction));
    func_0010CD14(&p->part);
    Vec offset = scale(add(scale((Vec)Bits(p->direction), 22.0f), (Vec)join(pair(0, 4.0f), zero)), p->size);
    s128 origin = Bits(p->origin);
    p->elapsed = 0;
    p->angle = 0;
    p->visible = 1;
    move(p, origin, bits(add((Vec)origin, offset)), 1.0f, 1.0f);
    p->active = 0;
    fade(p, 1.0f, size * 13.0f, 1.0f);
}
