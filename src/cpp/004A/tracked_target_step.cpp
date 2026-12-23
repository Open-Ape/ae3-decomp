#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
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

/* Layout inferred from the step handlers, name checks and tracked positions. */
/* 32 characters, copied and compared as two quadwords. */
struct Name {
    union {
        char text[32];
        struct { s128 lo, hi; };
    };
    Name() {}
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
    Name &operator=(const Name &n)
    {
        lo = n.lo;
        hi = n.hi;
        return *this;
    }
};
struct Header {
    u8 pad[0x20];
    Name name;
    bool matches(const Name &n) const { return equalHalf(name.lo, n.lo) && equalHalf(name.hi, n.hi); }
};
struct Part;
struct Methods {
    u8 pad[8];
    Part *(*find)(Part *, s128);
    u8 pad0C[0x30];
    s32 (*state)(Part *);
};
struct Part {
    Methods *vt;
    u8 pad04[0x2C];
    s128 position;
    u8 pad40[12];
    u32 mode;
    bool valid() const { return mode < 2; }
};
struct Handle { Part *ptr; s32 generation; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    u8 pad14[0x40 - 0x14];
    void *target;
    u8 pad44[0x30];
    u8 step[0xD0 - 0x74];
    Name key;
    u8 padF0[0x60];
    s32 mode;
    u8 pad154[0x14];
    Handle track;
    bool keyEmpty() const { return equalHalf(key.lo, 0) && equalHalf(key.hi, 0); }
};
struct Action {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x10];
    s32 state;
    u8 pad20[0x658 - 0x20];
    Handle source;
    void set(s32 n) { if (state != 1) state = n; }
};
struct Self { void *vt; Action *action; };

extern "C" {
extern const Name D_006CEF10, D_006CEF30;
extern const s128 D_006CE780;
s32 EntityHandle_isValid(Handle *);
Part *func_0020B468(Handle *);
s32 func_00183240(void *, s32);
s32 func_0017C39C(void *, s32);
s32 func_0018B2C4(void *, s128 *);

s32 func_004A197C(Self *self, void *ctx)
{
    s128 first, second;
    Name name = D_006CEF10;
    Action *action = self->action;
    Header *header = action->actor->header;
    name = D_006CEF30;
    if (header->matches(name)) {
        if (EntityHandle_isValid(&action->source)) {
            if (func_0020B468(&self->action->source)->valid()) {
                Part *part = func_0020B468(&self->action->source);
                Part *child = part->vt->find(part, D_006CE780);
                if (child->vt->state(child) != 1) {
                    self->action->set(2);
                    func_00183240(ctx, 1);
                    func_0017C39C(self->action->actor->step, 11);
                }
            }
        } else if (!self->action->actor->keyEmpty()) {
            self->action->set(0);
            func_00183240(ctx, 1);
            func_0017C39C(self->action->actor->step, 11);
        }
        if (self->action->actor->target) {
            first = func_0020B468(&self->action->actor->track)->position;
            if (func_0018B2C4(self->action->actor->target, &first)) {
                self->action->set(2);
                func_00183240(ctx, 1);
                func_0017C39C(self->action->actor->step, 11);
                self->action->actor->mode = 2;
            }
        }
    } else if (action->actor->target) {
        second = func_0020B468(&action->actor->track)->position;
        if (func_0018B2C4(self->action->actor->target, &second))
            func_00183240(ctx, 2);
    }
    return 0;
}
}
