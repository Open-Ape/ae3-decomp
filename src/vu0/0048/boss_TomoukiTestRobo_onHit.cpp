#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: use the VU0 constant register. */
register Vec unit asm("vf0");

/* The compiler converts between the two 128-bit modes only through a variable. */
static inline s128 bits(Vec v) { return (s128)v; }

/* Replaces the Y word and keeps the others. */
static inline s128 withY(s128 v, f32 y)
{
    Pair low;
    /* matching device: interleave X and the new Y. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), low);
}

static inline Vec normalized(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec negated(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Parameters of the hit callback. */
struct Params {
    s128 direction, position;
    f32 amount;
    s128 name;
    s64 serial;
};

/* The last eight hits. */
struct History {
    Params items[8];
    s32 index;
};

/* The write position is passed on its own: the first read goes through the history, the update through the actor. */
static inline void record(History &history, s32 &index, Params &hit)
{
    history.items[history.index] = hit;
    index = index == 7 ? 0 : index + 1;
}

struct Part;
struct PartTable { s32 (*kind)(Part *); };
struct Part { PartTable *vt; };
struct Player;
struct PlayerTable {
    void *pad[2];
    Part *(*find)(Player *, s128);
};
struct Player { PlayerTable *vt; };
struct Source { u8 pad[0x48]; s32 kind; };

struct Gauge {
    f32 current, level, maximum;
    bool lower(f32 value)
    {
        if (current < value)
            return false;
        current = value;
        return true;
    }
};

/* Inferred from the field accesses; each hit scales the speed and turns the actor along the flat direction. */
struct boss_TomoukiTestRobo {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x2B];
    u8 active;
    f32 delay;
    u8 gap80[0x198];
    f32 speedScale, turnRate;
    u8 gap220[0x1720];
    u8 sound[0x184];
    Gauge gauge;
    u8 gap1AD0[0x54];
    f32 turn;
    u8 gap1B28[8];
    s128 direction, offset;
    u8 gap1B50[0x40];
    f32 speed;
    u8 gap1B94[12];
    History history;
    u8 gap1E24[0x420];
    u8 meter[0x40];
    s128 knock;

    void push(s128 flat, f32 speed, f32 turn)
    {
        direction = bits(normalized(flat));
        offset = 0;
        this->speed = speed;
        this->turn = turn;
    }

    bool ready() const { return active && delay <= 0.0f; }
    bool open() const { return mode < 2; }
};

extern "C" {
s32 func_0044BE58(History *, Params *);
Player *getPlayer();
void func_0010CD14(void *);
void func_0010A590(void *, f32);
void func_001043E8(boss_TomoukiTestRobo *, s32, u8);
/* The 16-byte part name "player". */
extern const s128 D_006C1870;

s32 boss_TomoukiTestRobo_onHit(boss_TomoukiTestRobo *p, Source *source, s32, Params *hit)
{
    /* matching device: keep the result in t5, so that each path sets it again after its calls. */
    register s32 result asm("t5") = 0;
    if (p->open() && source->kind != 6) {
        History &history = p->history;
        if (!func_0044BE58(&history, hit)) {
            result = 0;
            goto done;
        }
        record(history, p->history.index, *hit);
        Player *player = getPlayer();
        Part *part = player->vt->find(player, D_006C1870);
        if (part && part->vt->kind(part) != 0x29) {
            func_0010CD14(p->sound);
            result = 2;
            goto done;
        }
        p->push(withY(hit->direction, 0.0f), hit->amount * p->speedScale, p->turnRate);
        if (!p->ready()) {
            result = 2;
            goto done;
        }
        f32 amount = hit->amount;
        func_0010A590(p->meter, amount);
        if (p->gauge.lower(p->gauge.level - amount)) {
            if (p->gauge.current / p->gauge.maximum < 0.0f) {
                func_001043E8(p, 7, 1);
                result = 1;
                goto done;
            }
            p->knock = bits(negated((Vec)hit->direction));
            result = 1;
            goto done;
        }
        result = 1;
    }
done:
    return result;
}
}
