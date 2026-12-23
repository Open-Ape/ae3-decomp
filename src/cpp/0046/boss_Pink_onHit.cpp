#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* Parameters of the hit callback. */
struct Params {
    s128 direction, position;
    f32 amount;
    s128 name;
    s64 serial;
    Params(s128 n, s128 d, s128 p, f32 a, s64 s) : direction(d), position(p), amount(a), name(n), serial(s) {}
};

/* The last eight hits. */
struct History {
    Params items[8];
    s32 index;
};

/* The write position is passed on its own: the first read goes through the history, the update through the actor. */
static inline void record(History &history, s32 &index, const Params &hit)
{
    history.items[history.index] = hit;
    index = index == 7 ? 0 : index + 1;
}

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

struct boss_Pink;

/* The other side of the hit. */
struct Source {
    struct Table {
        u8 pad[0x18];
        s32 (*notify)(Source *, boss_Pink *, s32, const Params *);
    } *vt;
    u8 pad4[0x44];
    s32 kind;
};

/* Inferred from the field accesses; the state numbers belong to the state machine at 0x00465F54. */
struct boss_Pink {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[8];
    s32 state;
    u8 gap5C[0x1F];
    bool active;
    f32 delay;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[0x60];
    bool counter, alternate;
    u8 gap146[0x207A];
    u8 spark[5][0x80];
    u8 gap2440[0x584];
    Gauge gauge;
    u8 gap29D0[0x60];
    u8 sound[0x44];
    f32 scale;
    u8 gap2A78[0x58];
    History history;
    void *marks;
    u8 meter[0x40];

    bool ready() const { return active && delay <= 0.0f; }
    bool open() const { return mode < 2; }
};

extern "C" {
extern s64 D_006A2F28;
extern const char D_006BD258[];
/* The 16-byte attack name "bash". */
extern const s128 D_006BDB20;
/* matching device: the matched definition returns bool. */
s32 func_00108AB8();
/* matching device: the matched definition takes the history as a word. */
s32 func_0044BE58(History *, const Params *);
void func_0010EFE0(void *, const char *);
void func_001043E8(boss_Pink *, s32, u8);
void func_002465D0(void *);
void func_0010CD9C(void *);
/* matching device: the matched definition takes the source as a word. */
s32 isPlayer(Source *);
s128 func_00108830();
/* matching device: the matched definition returns a word that is not used here. */
void func_00208CE8(void *, const Params *);
void func_0010A590(void *, f32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* Decides how the actor takes a hit: 0 ignores it, 1 accepts it and 2 blocks it. */
extern "C" s32 boss_Pink_onHit(boss_Pink *self, Source *source, s32, const Params *hit)
{
    /* matching device: keep the result in t2, so that each path sets it again after its calls. */
    register s32 result asm("t2");
    if (!func_00108AB8()) {
        result = 0;
        goto done;
    }
    if (!self->open()) {
        result = 0;
        goto done;
    }
    if (!self->ready()) {
        result = 0;
        goto done;
    }
    if (self->scale != 1.0f) {
        result = 0;
        goto done;
    }
{        History &history = self->history;
        if (!func_0044BE58(&history, hit)) {
            result = 0;
            goto done;
        }
        record(history, self->history.index, *hit);
        s32 state = self->state;
        if (state == 17) {
            result = 0; goto done;
        }
        if (state == 13) {
            func_0010EFE0(self->model, D_006BD258);
            result = 1;
            goto done;
        }
        if (source->kind == 7 && !self->alternate) {
            if (state == 1) {
                func_001043E8(self, 3, 1);
            }
            result = 0;
            goto done;
        }
        func_002465D0(self->sound);
        func_0010CD9C(self->spark[0]);
        func_0010CD9C(self->spark[1]);
        func_0010CD9C(self->spark[2]);
        func_0010CD9C(self->spark[3]);
        func_0010CD9C(self->spark[4]);
        if (self->counter) {
            if (isPlayer(source)) {
                f32 five = 5.0f;
Params reply(D_006BDB20, Pack(0.0f, 1.0f, 0.0f, 0.0f), func_00108830(), five, nextSerial());
source->vt->notify(source, self, 0, &reply);
                result = 0;
                goto done;
            }
            result = 2;
            goto done;
        }
        func_00208CE8(self->marks, hit);
        f32 amount = hit->amount;
        if (self->gauge.lower(self->gauge.level - amount)) {
            func_0010A590(self->meter, amount);
            if (self->gauge.current / self->gauge.maximum < 0.0f) {
                func_001043E8(self, 13, 1);
                result = 1;
                goto done;
            }
        }
        result = 1;
}
done:
    return result;
}
