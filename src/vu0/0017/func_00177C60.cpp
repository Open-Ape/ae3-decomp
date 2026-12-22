/* Built with the flags of its neighbours in this group. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline bool equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* Layouts inferred from the state selection and the sweep reset. */
struct Name { Words lo, hi; };
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i < count ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
};
struct Header {
    u8 pad[0x20];
    Name name;
    bool same(const Name &n) const
    {
        return equalHalf((s128)name.lo, (s128)n.lo) && equalHalf((s128)name.hi, (s128)n.hi);
    }
};
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    Table *table;
};
struct State {
    void *vt;
    Body *body;
    u8 data[0x18];
    void *item;
    s32 timer;
    bool flag, pad29, active;
    void set(void *value)
    {
        item = value;
        timer = 0;
        flag = false;
        active = true;
    }
};
/* The guard is a structure member, so storing it forces the actor to be read again. */
struct Guard { s8 done; };
struct Handler { const void *vt; };
struct Sweep {
    f32 angle, rate, limit, radius;
    bool loose;
    u8 pad11[0x13];
    bool done;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x14];
    State state;
    u8 pad4C[0x42C - 0x4C];
    Handler *handler;
    u8 pad430[0x4C8 - 0x430];
    s32 primary[3];
    u8 pad4D4[0x580 - 0x4D4];
    Sweep sweep;
};

extern "C" {
extern const Name D_006CE830;
extern const void *D_006A6718;
extern Guard D_00732128;
extern Handler D_00732130;
s32 func_0018B5E8(void *, s32);
}

extern "C" s32 func_00177C60(Self *self)
{
    Actor *actor = self->actor;
    self->sweep.radius = self->sweep.limit = self->sweep.rate = self->sweep.angle = 0.0f;
    self->sweep.done = false;
    self->sweep.loose = false;
    Body *body = actor->body;
    self->state.body = body;
    body->state = self->state.data;
    State *state = &self->state;
    Header *header = actor->header;
    Name key = D_006CE830;
    if (header->same(key)) {
        if (!D_00732128.done) {
            D_00732130.vt = &D_006A6718;
            D_00732128.done = 1;
        }
        state->set(self->actor->table->get(1));
        self->handler = &D_00732130;
    } else {
        state->set(actor->table->get(2));
        self->handler = 0;
    }
    func_0018B5E8(self->primary, 3);
    return 0;
}
