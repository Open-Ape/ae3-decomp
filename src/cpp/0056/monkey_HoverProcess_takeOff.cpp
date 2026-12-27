#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

struct State {
    int first, second;
    State() {}
    State(const State &o) : first(o.first), second(o.second) {}
    State operator=(const State &o) { first = o.first; second = o.second; return *this; }
};
struct Name { s128 v[2]; };
/* matching device: a separate type gives the name argument its own stack slot. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));
struct Mover { int w[10]; };
struct Effect { s16 first, second; };
struct Body { u8 pad0[0x40]; u128 position; };
struct Actor { u8 pad0[0x14]; Body *body; };
/* Layout inferred from the field offsets used here. */
/* matching device: vector halves keep the kind load ahead of the stack stores. */
struct Kind { v4si v[2]; };
struct Missile {
    void *table;
    Actor *actor;
    State state;
    u8 pad10[0x10];
    Kind kind;
    u8 pad40[0x138];
    Mover mover;
    Effect trail, jets[2];
};

extern "C" {
extern Name D_007065B0, D_007065D0, D_007065F0, D_00706610, D_00706630;
extern Name D_00706650, D_00706670, D_00706690, D_007066B0;
extern State monkey_HoverProcess_Step_SpeedUp;
void effects_playAt(Effect *, const Text *, u128);
void MonkeyMotion_construct(Mover *, Body *, const Name *, f32);
s32 MonkeyMotion_isAtAnyTrigger(Mover *);
int monkeyProcess_update(void *, int);
int sound_playAt(const Name *, u128, int, int, int, int, int, f32);
void monkey_HoverProcess_moveEffects(Missile *);
int monkey_HoverProcess_takeOff(Missile *, int);
}

/* matching device: the ordered asm steps fix where the name copies land in the compare. */
static inline u64 Pack(u128 a, u128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    u64 packed;
    __asm__ volatile("ppach %0,$0,%1" : "=r"(packed) : "r"(eq));
    return packed;
}

/* matching device: next is already loaded before the pack step. */
static inline u64 PackAfter(u128 a, u128 b, u128 next)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    u64 packed;
    __asm__ volatile("ppach %0,$0,%1" : "=r"(packed) : "r"(eq), "r"(next));
    return packed;
}

/* matching device: ordered sltiu keeps the flag and the later store separate. */
static inline s32 AllOnes(u64 packed)
{
    s32 r;
    __asm__ volatile("sltiu %0,%1,1" : "=r"(r) : "r"(~packed));
    return r;
}

/* Copies name to the stack and tells whether it is the kind of this missile. */
static inline bool Match(const Missile *self, Name &copy, const Name &name)
{
    bool same = false;
    s128 low = name.v[0], high = name.v[1];
    u64 packed = PackAfter((u128)self->kind.v[0], low, high);
    copy.v[0] = low;
    s32 first = AllOnes(packed);
    copy.v[1] = high;
    if (first)
        same = AllOnes(Pack((u128)self->kind.v[1], high));
    return same;
}

static inline void Copy(Name &to, const Name &from)
{
    to.v[0] = from.v[0];
    to.v[1] = from.v[1];
}

static inline void Spawn(Effect *effect, Name &name, Text &copy, const Name &source, const Body *body)
{
    copy = *(const Text *)&source;
    name.v[0] = source.v[0];
    name.v[1] = source.v[1];
    effects_playAt(effect, &copy, body->position);
}

/* Third step of the attack in flight: plays the start motion with trail, jets and sounds until its marked moment. */
int monkey_HoverProcess_takeOff(Missile *self, int arg)
{
    Mover *mover = &self->mover;
    if (!mover->w[0]) {
        Body *body = self->actor->body;
        Mover started;
        Name first, second;
        Effect effect;
        Text texts[3];

        if (Match(self, second, D_007065B0))
            Copy(first, D_007065D0);
        else
            Copy(first, D_007065F0);
        MonkeyMotion_construct(&started, body, &first, 1.0f);
        *mover = started;
        Spawn(&effect, second, texts[0], D_00706610, body);
        self->trail = effect;
        if (Match(self, second, D_00706630)) {
            Spawn(&effect, first, texts[1], D_00706650, body);
            self->jets[0] = effect;
            Spawn(&effect, first, texts[2], D_00706670, body);
            self->jets[1] = effect;
        }
        f32 volume = 1.0f;
        monkey_HoverProcess_moveEffects(self);
        u128 position = body->position;
        Copy(second, D_00706690);
        sound_playAt(&second, position, 64, 64, 0, 0, 0, volume);
        position = body->position;
        Copy(second, D_007066B0);
        sound_playAt(&second, position, 64, 64, 0, 0, 0, volume);
    } else if (MonkeyMotion_isAtAnyTrigger(mover)) {
        State next(monkey_HoverProcess_Step_SpeedUp);
        self->state = next;
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
