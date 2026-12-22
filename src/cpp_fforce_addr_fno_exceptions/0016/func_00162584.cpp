/* matching device: -fforce-addr keeps the curve destination pointers live across calls and -fno-exceptions drops
   the cleanup region of the allocation, which frees the callee-saved registers retail uses. */
#include "common.h"

namespace EmitterCopyInit {


extern "C" {
extern u8 D_006A5E20[];
void func_0016E3FC(void *, void *);
}

/* The Japanese version has no generator of its own for the effects: it draws from the shared one. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern u8 D_00698E48[];
f32 func_0036F4D4(void *);
}
static inline f32 randomUnit() { return func_0036F4D4(D_00698E48); }
#else
extern "C" f32 func_00168DAC();
static inline f32 randomUnit() { return func_00168DAC(); }
#endif

/* Layout inferred from the two range and five curve initializers. */
struct Curve {
    f32 (*evaluate)(f32);
    u8 reverse, invert, relative, pad;
    f32 start, startMax, end, endMax;
};

struct Span {
    f32 base, upper, delta, deltaMax;
    Curve *curve;

    void set(Curve *c) {
        f32 d, e;
        if (c->relative) {
            d = c->end;
            e = c->endMax;
        } else {
            d = c->end - c->start;
            e = c->endMax - c->startMax;
        }
        f32 a = c->start, b = c->startMax;
        Span tmp;
        tmp.base = a;
        tmp.upper = b;
        tmp.delta = d;
        tmp.deltaMax = e;
        tmp.curve = c;
        *this = tmp;
    }
};

struct Sample {
    f32 base, delta;
    Curve *curve;

    void set(Curve *c) {
        f32 a = c->start + (c->startMax - c->start) * randomUnit();
        f32 b = c->end + (c->endMax - c->end) * randomUnit();
        f32 d;
        if (c->relative)
            d = b;
        else
            d = b - a;
        Sample tmp;
        tmp.base = a;
        tmp.delta = d;
        tmp.curve = c;
        *this = tmp;
    }
};

struct Node { Node *next, *prev; void *value; };
/* matching device: retain the temporary allocator lifetime during list construction. */
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() {} };
struct List;
extern "C" void func_0049E38C(List *, const Alloc &);
struct List {
    Node *head;
    s32 capacity, count;

    List(s32 k, const Alloc &a = Alloc()) {
        func_0049E38C(this, a);
        capacity = k;
        count = 0;
    }
};

struct Settings {
    u8 pad[0x210];
    Curve curves[11];
};

struct Source {
    u8 pad[0x50];
    Settings settings;
};

struct State {
    void *vt;
    Source *source;
    void *owner;
    s32 w0C;
    f32 elapsed;
    List *list;
    f32 f18, f1C;
    Span span[5];
    Sample sample[2];
    s32 w9C;
    u8 sub[1];
};

extern "C" void func_00162584(State *self, void *owner, Source *source, s32 capacity)
{
    self->vt = D_006A5E20;
    self->source = source;
    self->owner = owner;
    self->w0C = 0;
    self->elapsed = 0;
    self->list = new List(capacity);
    self->f18 = 0;
    self->f1C = 0;
    Span *first = &self->span[1];
    func_0016E3FC(self->sub, (u8 *)source + 0x80);

    Settings *s = &self->source->settings;
    first->set(&s->curves[1]);
    self->span[2].set(&s->curves[2]);
    self->span[3].set(&s->curves[3]);
    self->span[0].set(&s->curves[0]);
    self->span[4].set(&s->curves[10]);
    self->sample[0].set(&s->curves[7]);
    self->sample[1].set(&s->curves[8]);
}

} // namespace EmitterCopyInit
