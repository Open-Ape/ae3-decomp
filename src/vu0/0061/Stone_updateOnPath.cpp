/* matching device: -mvu0-use-vf1-vf31 for direction and projection. */
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the reciprocal square root numerator. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Result { s16 first, second; };
struct Entry { s128 position; s128 rest[6]; };
struct String { char *text; };
struct Track { f32 (**vt)(Track *); };
/* Field roles inferred from the sample calls, direction tests and state changes. */
struct Actor {
    u8 pad[0x30];
    Vec pos;
    u8 pad40[0x140];
    Track **track;
    void *model;
    s32 state;
    bool valid;
    s128 target;
    String label;
    bool pending;
    Vec center;
    u8 pad1C0[4];
    s32 count;
    Vec axis;
    f32 time, goal;
    s32 frames;
    bool active;
    f32 elapsed;
    u8 pad1F4[0x190];
    s32 sound;
};

extern "C" {
extern f32 game_pictureTime;
extern Vec D_00745280;
extern s128 D_0071CAE0; /* "main_player" */
extern Name D_0071CAF0, D_0071CB10;
extern const char D_0071CB30[], D_0071CB48[], D_0071CBC0[], D_0071CBD0[], D_0071CBE0[];
extern const char D_0071CBF0[], D_0071CC00[], D_0071CC20[], D_0071CC30[];
u32 strlen(const char *) throw();
String *string_assignCharsN(String *, const char *, u32);
s32 RequestFlag_take(bool *);
void EntityModel_setPosition(void *, s128);
s128 EntityModel_getPosition(void *);
void Octaword_fromText(Name *, const char *);
void sound_play(const Name &);
void Timer_advance(f32 *, f32);
Entity *getPlayer();
s32 isInsideSpan(f32, f32, f32);
f32 Timer_get(f32 *);
Entry *Stone_samplePath(Entry *, Actor *, f32);
void Timer_set(f32 *, f32);
f32 fastCos(f32);
void luaParam_setNamespaceFromEntity(Actor *);
void luaParam_getName(Name *, const char *, const char *);
Result *effects_playAt(Result *, const Name &, s128);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void vibration_play(s32, const Name &, f32, f32);
}

static inline void setLabel(String &label, const char *s)
{
    string_assignCharsN(&label, s, strlen(s));
}

static inline bool targetPosition(Actor *self, s128 &pos)
{
    if (self->valid) {
        pos = self->target;
        return true;
    }
    return false;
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

static inline void sample(Actor *self, Entry &entry)
{
    Stone_samplePath(&entry, self, Timer_get(&self->time));
    EntityModel_setPosition(self->model, entry.position);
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

static inline Vec normal(Vec v)
{
    /* matching device: keep the reduction and final quotient in the same VU register. */
    register Vec length asm("vf2") = dot(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1));
    return __builtin_mips5900_vmulf(15, v, q, length);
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

/* matching device: each direction reuses its own name and result slots. */
static inline __attribute__((always_inline)) void start(Actor *self, Name &lookup, Name &temp,
                                                        Result &effect, Name &copy, f32 one, f32 zero, bool back)
{
    luaParam_setNamespaceFromEntity(self);
    /* matching device: form the first string address in a1 before setting up a2. */
    register const char *key asm("a1") = D_0071CB30;
    asm("" : "+r"(key));
    luaParam_getName(&lookup, key, D_0071CB48);
    s128 first;
    bool found;
    if (back) {
        /* matching device: retain the name in t6 for the later argument copy. */
        register s128 low asm("t6");
        /* matching device: clear t5 after the name load, then reuse it for the comparison flag. */
        register s128 clear asm("t5");
        /* matching device: keep the reverse lookup load ahead of the independent clear. */
        asm("lq %0,%2\n\tpor %1,$0,$0" : "=r"(low), "=r"(clear) : "m"(lookup.lo));
        temp.lo = clear;
        temp.hi = clear;
        first = low;
        s32 flag;
        /* matching device: reduce all four lanes together after the low-half store. */
        asm("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1"
            : "=r"(flag) : "r"(first), "m"(temp.lo));
        s32 same = flag && emptyName(lookup.hi);
        found = same ^ 1;
    } else {
        temp.lo = 0;
        temp.hi = 0;
        first = lookup.lo;
        found = different(lookup, temp);
    }
    if (found) {
        /* matching device: form the result pointer in a0 before loading the position. */
        register Result *out asm("a0") = &effect;
        asm("" : "+r"(out));
        s128 pos;
        /* matching device: load all four position lanes in the integer argument register. */
        asm("lq %0,%1" : "=r"(pos) : "m"(self->pos));
        /* matching device: keep the name copy in a1 and delay its stores until the other arguments are ready. */
        register Name *arg asm("a1") = &copy;
        s128 lo = first;
        s128 hi = lookup.hi;
        /* matching device: keep both source halves live across argument setup. */
        asm("" : "+r"(arg) : "r"(pos), "r"(out) : "memory");
        copy.lo = lo;
        copy.hi = hi;
        /* matching device: preserve the copy boundary for delay-slot scheduling. */
        while (0) {}
        effects_playAt(out, *arg, pos);
    }
    temp = D_0071CAF0;
    self->sound = sound_playAt(temp, (s128)self->pos, 64, 64, 1, 0, 0, one);
    /* matching device: keep the second pair of loads together after the sound handle store. */
    __builtin_memcpy(&temp, &D_0071CB10, sizeof(Name));
    vibration_play(0, temp, one, 0.3f);
    self->elapsed = zero;
}

/* Every frame for a stone with a path or without places: lets it fall to the ground, waits for a push and moves it by
 * one second of its path. */
extern "C" void Stone_updateOnPath(Actor *self)
{
    Name a, b;
    Result effect;
    Name forward, backward;
    Entry first, second;
    f32 time;
    switch (self->state) {
    case 0: {
        self->active = true;
        setLabel(self->label, D_0071CBC0);
        s128 position;
        if (targetPosition(self, position)) {
            EntityModel_setPosition(self->model, position);
            self->state = 1;
            self->frames = 0;
            if (self->count >= 31) {
                Octaword_fromText(&a, D_0071CBD0);
                sound_play(a);
            }
            return;
        }
        Vec p = (Vec)EntityModel_getPosition(self->model);
        EntityModel_setPosition(self->model, (s128)__builtin_mips5900_vadd(15, p, D_00745280, p));
        break;
    }
    case 1: {
        setLabel(self->label, D_0071CC30);
        if (!self->frames)
            self->active = true;
        ++self->frames;
        if (!RequestFlag_take(&self->pending))
            break;
        f32 zero = 0.0f;
        /* matching device: retain the shared FPU zero as the first max operand. */
        asm("" : "+f"(zero));
        Vec delta = __builtin_mips5900_vsub(15, self->pos, self->center, self->pos);
        Vec dir = normal(flat(delta, zero));
        f32 facing = xLane(dot(self->axis, dir));
        f32 threshold = fastCos(0.3141592443f);
        if (facing > threshold) {
            if (Timer_get(&self->time) < (*self->track)->vt[6](*self->track)) {
                self->state = 2;
                self->goal = self->time + 1.0f;
                start(self, a, b, effect, forward, 1.0f, zero, false);
                return;
            }
        } else if (facing < -threshold && Timer_get(&self->time) > zero) {
            self->state = 2;
            self->goal = zero >? (self->time - 1.0f);
            start(self, b, a, effect, backward, 1.0f, zero, true);
            return;
        }
        break;
    }
    case 2: {
        Timer_advance(&self->elapsed, 1.0f);
        self->active = true;
        updateTarget(self);
        f32 step = self->time < self->goal ? 1.0f : -1.0f;
        if (self->elapsed > 0.3f)
            Timer_advance(&self->time, step);
        setLabel(self->label, D_0071CBF0);
        if (isInsideSpan(self->elapsed, 0.35f, game_pictureTime)) {
            Octaword_fromText(&b, D_0071CC00);
            sound_play(b);
        }
        sample(self, first);
        if (!self->valid) {
            self->state = 0;
            if (self->count >= 31) {
                Octaword_fromText(&b, D_0071CC20);
                sound_play(b);
            }
            return;
        }
        if (absolute(Timer_get(&self->time) - self->goal) < 0.04f) {
            Timer_set(&time, self->goal);
            self->time = time;
            sample(self, second);
            self->frames = 0;
            self->state = 1;
        }
        break;
    }
    case 3:
        setLabel(self->label, D_0071CBE0);
        break;
    }
    RequestFlag_take(&self->pending);
}
