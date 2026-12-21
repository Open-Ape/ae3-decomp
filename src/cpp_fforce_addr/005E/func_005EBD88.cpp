/* matching device: -fforce-addr keeps both key halves relative to the actor. */
#include "m2c_ee_packed.h"

static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the comparison mask after the name stores. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

static inline s32 equalFirst(s128 a, s128 b)
{
    s128 cmp = m2c_ee_pceqw(a, b);
    s128 packed = m2c_ee_ppach(0, cmp);
    /* matching device: keep the first operand pair live until t7 receives the flag. */
    register s32 flag asm("t7");
    /* matching device: keep inversion and the final bit test together. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(packed), "r"(b));
    return flag;
}

struct Name {
    s128 lo, hi;
    bool matchesFirst(const Name &b) const
    {
        return equalFirst(lo, b.lo) && equal(hi, b.hi);
    }
    bool operator==(const Name &b) const
    {
        return equal(lo, b.lo) && equal(hi, b.hi);
    }
};

struct Phase {
    s32 mode;
    f32 time;
};

/* Names inferred from the path parameter, state transitions and timing checks. */
struct Actor {
    u8 pad[0xE0];
    Name name;
    u8 pad100[0xAC];
    f32 position;
    u8 pad1B0[0x124];
    f32 distance;
    s32 state;
    f32 target;
    Phase *phase;
    u8 pad2E4[0x86C];
    f32 remaining;

    bool near() const { return distance < 154.0f; }
};

extern "C" {
extern Name D_00719BC0, D_00719BE0, D_00719C00, D_00719C20, D_00719C40;
extern Name D_00719C60, D_00719C80, D_00719CA0, D_00719CC0;
extern const char D_00719CE0[];
extern f32 D_00635488;
extern s32 D_0064991C;
f32 func_005ED464(Actor *);
void func_005EA2F4(Actor *, const Name &);
void func_0037C384(Actor *);
f32 func_0037B960(const char *, f32);
f32 func_005ED570(Actor *, f32, f32);
void func_005ED720(Actor *, f32, f32);
}

struct Work { Name first, second; };

static inline bool special(Actor *self, Work &w)
{
    w.first = D_00719C20;
    return self->name.matchesFirst(w.first) || (w.second = D_00719C40, self->name == w.second);
}

extern "C" void func_005EBD88(Actor *self)
{
    Work w;
    f32 step = func_005ED464(self);
    switch (self->state) {
    case 0:
        w.first = D_00719BC0;
        func_005EA2F4(self, w.first);
        self->state = 1;
        break;
    case 1:
        w.first = D_00719BE0;
        func_005EA2F4(self, w.first);
        if (self->near())
            self->state = 2;
        break;
    case 2: {
        func_0037C384(self);
        w.first = D_00719C00;
        func_005EA2F4(self, w.first);
        f32 scale = func_0037B960(D_00719CE0, 1.0f);
        if (!special(self, w))
            scale = scale >? 1.0f;
        f32 speed = scale * 0.0149999978f;
        func_005ED720(self, speed, speed * 0.049999997f);
        if (func_005ED570(self, self->target, self->position) > 0.0f &&
            func_005ED570(self, self->target, self->position) < 0.5f) {
            w.second = D_00719C60;
            func_005EA2F4(self, w.second);
            self->state = 3;
            if (self->phase)
                delete self->phase;
            self->phase = new Phase;
            self->phase->time = 0.0f;
            self->phase->mode = 0;
        } else if (!self->near()) {
            self->state = 1;
        }
        break;
    }
    case 3:
        self->phase->time += D_00635488;
        if (self->remaining < 4.0f) {
            self->state = 2;
            break;
        }
        if (func_005ED570(self, self->target, self->position) > 2.0f) {
            w.second = D_00719C80;
            func_005EA2F4(self, w.second);
            self->state = 2;
            break;
        }
        switch (self->phase->mode) {
        case 0: {
            w.second = D_00719CA0;
            func_005EA2F4(self, w.second);
            f32 factor = 0.98f;
            /* matching device: load the default factor before reading the mode. */
            asm volatile("" : "+f"(factor));
            if (D_0064991C == 6)
                factor = 0.88f;
            f32 speed = step * factor;
            func_005ED720(self, speed, speed * 0.049999997f);
            if (self->phase->time > 3.0f)
                self->phase->mode = 1;
            break;
        }
        case 1:
            w.second = D_00719CC0;
            func_005EA2F4(self, w.second);
            func_005ED720(self, step * 0.8f, step * 0.0399999954f);
            if (self->phase->time > 5.0f)
                self->phase->mode = 0;
            break;
        }
        break;
    }
}
