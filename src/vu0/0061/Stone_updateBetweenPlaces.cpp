/* matching device: -mvu0-use-vf1-vf31 for direction and projection. */
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the reciprocal square root numerator. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Result { s16 first, second; };
struct Entry { s128 position, rotation, rest[5]; };
struct Slot { void (**vt)(Slot *, s32); };

/* Field roles inferred from motion, timer and effect calls. */
struct Actor {
    u8 pad[0x30];
    union { Vec pos; s128 positionBits; };
    u8 pad40[0xA8];
    f32 height;
    u8 padEC[0x44];
    Name key;
    u8 pad150[0x18];
    Slot slot;
    u8 pad16C[0x18];
    void *model;
    u8 pad188[0x1C];
    bool pending;
    Vec center;
    u8 pad1C0[0x2C];
    bool active;
    f32 elapsed;
    union { Vec origin; s128 originBits; };
    s128 rotation;
    u8 pad220[0x50];
    Vec end;
    u8 pad280[0x60];
    s128 floor;
    u8 pad2F0[0x60];
    s32 state;
    union { Vec last; s128 lastBits; };
    f32 idleTime, fallTime;
    s32 steps;
    f32 sign;
    bool enabled;
    s32 sound;
    bool atEnd;
    s32 status;
    f32 timer;
};

extern "C" {
extern f32 game_pictureTime;
extern Vec D_00649770;
extern s128 D_0071CAE0; /* "main_player" */
extern Name D_0071CAF0, D_0071CB10;
extern const char D_0071CB30[], D_0071CB48[], D_0071CB50[], D_0071CB60[];
void EntityTransform_construct(Entry *);
void EntityModel_setPlace(void *, Entry *);
s32 RequestFlag_take(bool *);
void Octaword_fromText(Name *, const char *);
void sound_play(const Name &);
void Timer_advance(f32 *, f32);
s32 stone_isPlayerRunning(Actor *);
Entity *getPlayer();
s32 isInsideSpan(f32, f32, f32);
f32 Timer_get(f32 *);
void luaParam_setNamespaceFromEntity(Actor *);
void luaParam_getName(Name *, const char *, const char *);
Result *effects_playAt(Result *, const Name &, s128);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void vibration_play(s32, const Name &, f32, f32);
s128 Vector_withHeight(s128, f32);
f32 Vector_dot(Vec, Vec);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void SoundEffect_keepAlive(void *);
void snapPlayer_release();
void cameras_shake(f32, f32, f32, f32);
}

static inline void updateTarget(Actor *self)
{
    Entity *player = getPlayer();
    if (player) {
        MainPlayerPart *mainPlayer = (MainPlayerPart *)player->query(D_0071CAE0);
        if (mainPlayer)
            mainPlayer->virtual_18((u128)self->pos);
    }
}

static inline f32 absolute(f32 f)
{
    /* matching device: use the scalar FPU absolute value. */
    asm("abs.s %0,%1" : "=f"(f) : "f"(f));
    return f;
}

static inline Vec flat(Vec v, f32 y)
{
    s128 xy;
    /* matching device: interleave Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    s128 zw = m2c_ee_pcpyud((s128)v, (s128)v);
    return (Vec)m2c_ee_pcpyld(zw, xy);
}

static inline Vec dot(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vmul(15, a, b, a);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    return __builtin_mips5900_vaddbc(15, t, t, 4, t);
}

static inline Vec unitToCenter(Vec v)
{
    /* matching device: keep the projected length and unit vector in vf1. */
    register Vec length asm("vf1") = dot(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1));
    length = __builtin_mips5900_vmulf(15, v, q, length);
    return length;
}

static inline Vec unitForSide(Vec v)
{
    /* matching device: reduce in vf2 and retain that register through the reciprocal square root. */
    register Vec length asm("vf2") = dot(v, v);
    asm volatile("vrsqrt Q,$vf0w,%0x\n\tvwaitq\n\tvmulq.xyzw %0,%1,Q" : "+j"(length) : "j"(v));
    return length;
}

static inline Vec unitForFacing(Vec v)
{
    /* matching device: reduce and rescale in vf4 to preserve the axis operands. */
    register Vec length asm("vf4") = dot(v, v);
    asm volatile("vrsqrt Q,$vf0w,%0x\n\tvwaitq\n\tvmulq.xyzw %0,%1,Q" : "+j"(length) : "j"(v));
    return length;
}

static inline f32 xLane(Vec v)
{
    f32 x;
    /* matching device: extract the low word before the FPU transfer. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline bool different(const Name &a, const Name &b)
{
    s32 same = sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
    return same ^ 1;
}

static inline Vec delta(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline f32 yLane(Vec v)
{
    return xLane((Vec)m2c_ee_prot3w((s128)v));
}

static inline bool inRange(Actor *self)
{
    Entity *r = getPlayer();
    return absolute(yLane((Vec)(u128)r->position) - yLane(self->pos)) < self->height * 0.5f;
}

static inline Vec facingDirection(Actor *self, f32 zero)
{
    Vec v = delta(self->end, self->origin);
    return unitForFacing((Vec)Vector_withHeight((s128)v, zero));
}

static inline f32 length(Vec d)
{
    return __builtin_sqrtf(Vector_dot(d, d));
}

static inline s32 nearEnd(s128 pos, Actor *self, f32 zero)
{
    return length(delta(flat((Vec)pos, zero), flat(self->end, zero))) < 1.0f;
}

static inline bool empty(Actor *self)
{
    return emptyName(self->key.lo) && emptyName(self->key.hi);
}

static inline bool hasKey(Actor *self)
{
    s32 same = emptyName(self->key.lo) && emptyName(self->key.hi);
    return same ^ 1;
}

static inline bool below(f32 a, f32 b)
{
    return a < b;
}

/* matching device: reuse the two caller-owned name slots for all three effects. */
static inline __attribute__((always_inline)) void spawn(Actor *self, Name &lookup, Name &temp,
                                                        Result &effect, Name &copy, const char *name)
{
    luaParam_setNamespaceFromEntity(self);
    /* matching device: form the first string address in a1 before setting up a2. */
    register const char *key asm("a1") = name;
    asm("" : "+r"(key));
    /* matching device: complete the suffix address before moving the output pointer. */
    register const char *suffix asm("a2") = D_0071CB48;
    asm("" : "+r"(suffix));
    luaParam_getName(&lookup, key, suffix);
    temp.lo = 0;
    temp.hi = 0;
    if (different(lookup, temp)) {
        /* matching device: materialize the result slot in a0 before the position load. */
        register Result *out asm("a0") = &effect;
        asm("" : "+r"(out));
        s128 pos;
        /* matching device: load all four position lanes in the integer argument register. */
        asm("lq %0,%1" : "=r"(pos) : "m"(self->pos));
        /* matching device: keep the name copy in a1 and delay its stores until the other arguments are ready. */
        register Name *arg asm("a1") = &copy;
        s128 lo = lookup.lo;
        s128 hi = lookup.hi;
        /* matching device: keep both source halves live across argument setup. */
        asm("" : "+r"(arg) : "r"(pos), "r"(out) : "memory");
        copy.lo = lo;
        copy.hi = hi;
        /* matching device: preserve the copy boundary for delay-slot scheduling. */
        while (0) {}
        effects_playAt(out, *arg, pos);
    }
}

/* Every frame for a stone between two marked places: a push moves it 6.5 units on or back, and at the end it can drop
 * to a third place. */
extern "C" void Stone_updateBetweenPlaces(Actor *self)
{
    Name a, b;
    Result effect;
    Name forward, backward, landing;
    Entry entry;
    switch (self->state) {
    case 0:
        self->positionBits = self->originBits;
        self->state = 1;
        self->active = false;
        self->idleTime = 0.0f;
        self->timer = 0.0f;
        /* fall through */
    case 1: {
        if (empty(self)) {
            self->active = self->atEnd;
            self->slot.vt[0](&self->slot, self->atEnd);
        } else {
            self->active = false;
        }
        Timer_advance(&self->idleTime, 1.0f);
        self->elapsed = 0.0f;
        if (stone_isPlayerRunning(self))
            self->timer += game_pictureTime;
        else
            self->timer = 0.0f;
        if (!self->enabled || !(self->timer >= 0.0f) || !inRange(self))
            break;
        /* matching device: keep the first direction in vf4 while loading the path again. */
        register Vec first asm("vf4") = facingDirection(self, 0.0f);
        Vec end = self->end;
        /* matching device: issue the axis address before moving zero to f12. */
        register f32 zero asm("$f12");
        asm("mov.s %0,%1" : "=f"(zero) : "f"(0.0f), "m"(D_00649770));
        /* matching device: keep the origin and axis loads after the scalar argument. */
        asm("" ::: "memory");
        Vec origin = self->origin;
        Vec axis = D_00649770;
        /* matching device: finish the second subtraction in vf2 before the first projection. */
        register Vec span asm("vf2") = delta(end, origin);
        asm("" : "+j"(span), "+j"(axis));
        /* matching device: keep the first projection in vf1. */
        register Vec proj asm("vf1") = __builtin_mips5900_vmul(15, first, axis, axis);
        proj = __builtin_mips5900_vaddbc(11, proj, proj, 2, proj);
        proj = __builtin_mips5900_vaddbc(15, proj, proj, 4, proj);
        f32 facing = xLane(proj);
        /* matching device: preserve the second direction in vf2 through the center calculation. */
        register Vec dir asm("vf2") = unitForSide((Vec)Vector_withHeight((s128)span, zero));
        Vec pos = self->pos;
        Vec center;
        /* matching device: transfer the position before loading the center into the VU. */
        asm("lqc2 %0,%1" : "=j"(center) : "m"(self->center), "j"(pos));
        /* matching device: keep the subtraction in vf1 until Y is cleared. */
        register Vec d asm("vf1") = delta(center, pos);
        asm("" : "+j"(d));
        Vec toCenter = unitToCenter(flat(d, 0.0f));
        /* matching device: accumulate the side projection in vf1. */
        register Vec projected asm("vf1") = __builtin_mips5900_vmul(15, dir, toCenter, toCenter);
        projected = __builtin_mips5900_vaddbc(11, projected, projected, 2, projected);
        projected = __builtin_mips5900_vaddbc(15, projected, projected, 4, projected);
        f32 side = xLane(projected);
        if (facing > 0.84f && side < -0.84f) {
            if (nearEnd((s128)self->pos, self, 0.0f))
                break;
            self->state = 2;
            Entity *player = getPlayer();
            if (player) {
                MainPlayerPart *mainPlayer = (MainPlayerPart *)player->query(D_0071CAE0);
                /* matching device: keep a0 live on the non-null path for the branch-likely delay slot. */
                register Actor *slot asm("a0");
                asm volatile("" : "=r"(slot));
                if (mainPlayer) {
                    /* matching device: end the a0 dependency before setting up the virtual call. */
                    asm volatile("" : : "r"(slot));
                    mainPlayer->virtual_18((u128)self->pos);
                }
            }
            spawn(self, a, b, effect, forward, D_0071CB30);
            b = D_0071CAF0;
            self->sound = sound_playAt(b, (s128)self->pos, 64, 64, 1, 0, 0, 1.0f);
            b = D_0071CB10;
            /* matching device: place the gain in f12 after the sound handle store. */
            register f32 gain asm("$f12") = 1.0f;
            asm("" : "+f"(gain));
            vibration_play(0, b, gain, 0.3f);
            self->lastBits = self->positionBits;
            self->sign = 1.0f;
        } else if (facing < -0.84f && side > 0.84f && self->steps > 0) {
            self->state = 2;
            updateTarget(self);
            spawn(self, b, a, effect, backward, D_0071CB30);
            a = D_0071CAF0;
            self->sound = sound_playAt(a, (s128)self->pos, 64, 64, 1, 0, 0, 1.0f);
            a = D_0071CB10;
            /* matching device: place the gain in f12 after the sound handle store. */
            register f32 gain asm("$f12") = 1.0f;
            asm("" : "+f"(gain));
            vibration_play(0, a, gain, 0.3f);
            self->lastBits = self->positionBits;
            self->sign = -1.0f;
        }
        break;
    }
    case 2: {
        self->active = false;
        if ((u8)SHandle_isAlive(self->sound))
            SoundEffect_keepAlive(SHandle_h2p(self->sound));
        Timer_advance(&self->elapsed, 1.0f);
        /* matching device: carry all four position components across the calls in s2. */
        register Vec pos asm("s2") = self->pos;
        if (self->elapsed > 0.2f) {
            Vec path = delta(self->end, self->origin);
            /* matching device: keep the horizontal displacement in vf1. */
            register Vec raw asm("vf1") = (Vec)Vector_withHeight((s128)path, 0.0f);
            /* matching device: use vf2 for both the squared length and the scaled result. */
            register Vec dir asm("vf2") = dot(raw, raw);
            /* matching device: wait for Q before fetching the frame time and sign. */
            asm volatile("vrsqrt Q,$vf0w,%0x\n\tvwaitq" : "+j"(dir));
            /* matching device: use f0 for the signed duration and f1 for its sign. */
            register f32 frameTime asm("$f0") = game_pictureTime;
            register f32 sign asm("$f1") = self->sign;
            /* matching device: finish the frame time load before forming the scale address. */
            asm("" : "+f"(frameTime));
            /* matching device: pair the direction normalization with the signed time product. */
            asm("vmulq.xyzw %0,%2,Q\n\tmul.s %1,%1,%3"
                : "+j"(dir), "+f"(frameTime) : "j"(raw), "f"(sign), "m"(game_pictureTime));
            f32 rate = frameTime;
            /* matching device: reuse f1 for the speed constant and produce the broadcast value in f2. */
            register f32 factor asm("$f1") = 10.0f;
            register f32 speed asm("$f2");
            asm("mul.s %0,%1,%2" : "=f"(speed) : "f"(rate), "f"(factor));
            /* matching device: broadcast the low lane in vf1 before reloading the saved position. */
            register Vec mult asm("vf1") = __builtin_mips5900_vpromotef(speed);
            Vec step = __builtin_mips5900_vmulbc(15, dir, mult, 1, mult);
            pos = __builtin_mips5900_vadd(15, pos, step, step);
        }
        /* matching device: retain the integer register at the end of the conditional movement. */
        asm("" : "+r"(pos));
        f32 frame = game_pictureTime;
        if (isInsideSpan(Timer_get(&self->elapsed), 0.2f, frame)) {
            Octaword_fromText(&b, D_0071CB50);
            sound_play(b);
        }
        updateTarget(self);
        self->status = 0;
        self->pos = pos;
        RequestFlag_take(&self->pending);
        if (length(delta(pos, self->last)) > 6.5f) {
            s32 near = nearEnd((s128)pos, self, 0.0f);
            if (hasKey(self) && near) {
                snapPlayer_release();
                self->fallTime = 0.0f;
                self->state = 3;
            } else {
                s32 n = self->steps;
                if (self->sign > 0.0f) {
                    /* matching device: store the existing 0 or 1 byte without another truth test. */
                    *(u8 *)&self->atEnd = near;
                    self->steps = n + 1;
                } else {
                    self->atEnd = false;
                    self->steps = n - 1;
                }
                snapPlayer_release();
                self->idleTime = 0.0f;
                self->state = 1;
            }
        }
        break;
    }
    case 3: {
        self->slot.vt[0](&self->slot, 1);
        self->active = false;
        Timer_advance(&self->fallTime, 1.0f);
        f32 speed = -self->fallTime;
        Vec drop = (Vec)m2c_ee_vec4_bits(0.0f, speed + speed, 0.0f, 0.0f);
        Vec pos = __builtin_mips5900_vadd(15, self->pos, drop, drop);
        self->pos = pos;
        f32 floorY = yLane((Vec)self->floor);
        if (below(yLane(pos), floorY)) {
            self->pos = flat(pos, floorY);
            cameras_shake(1.3f, -1.5f, 0.16f, 0.0f);
            spawn(self, b, a, effect, landing, D_0071CB60);
            self->state = 4;
        }
        break;
    }
    case 4:
        self->active = true;
        self->slot.vt[0](&self->slot, 1);
        self->state = 5;
        break;
    case 5:
        break;
    }
    EntityTransform_construct(&entry);
    entry.position = (s128)self->pos;
    entry.rotation = self->rotation;
    EntityModel_setPlace(self->model, &entry);
}
