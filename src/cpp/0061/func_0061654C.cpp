#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef float Vec __attribute__((vector_size(16)));
struct Hit {
    u128 v[5];
};
struct Ring {
    Hit hits[8];
    s32 index;
};
struct Name {
    inline Name(const char *text);
    s64 text[4] __attribute__((aligned(16)));
};
struct Timer {
    inline Timer(f32 start);
    f32 start;
};
struct Part {
    virtual void play(s32 on);
    u8 pad[0x14];
};
struct Slot { u8 pad[0x120]; };
struct Target;
struct Targets {
    s32 allocator;
    Target **begin, **end, **limit;
};
struct Object {
    u8 pad[0x1A0];
    Targets targets;
    Timer timer;
    Part part;
    Slot slot;
    u8 pad2EC[4];
    f32 f2F0;
    u8 pad2F4[0xC];
    Ring ring;
};

extern "C" {
extern const char D_0071CCC0[];
extern const char D_0071CD50[];
void _ZSt20__throw_out_of_rangePKc(const char *);
s32 func_0044BE58(Ring *, Hit *);
f32 func_0037A6E4(Timer *);
void func_0037D820(Slot *, Name *);
void func_0035AB88(Name *, const char *);
void func_0037A6DC(Timer *, f32);
u128 func_0037A948();
void func_00616ACC(Target *, void *, Vec);
}


inline Name::Name(const char *text) { func_0035AB88(this, text); }
inline Timer::Timer(f32 start) { func_0037A6DC(this, start); }

static inline u32 count(Object *self)
{
    return u32(self->targets.end - self->targets.begin);
}

static inline Target *&get(Object *self, u32 i)
{
    return *(self->targets.begin + i);
}

/* The checked element access of a vector. */
static inline Target *&at(Object *self, u32 i)
{
    if (i >= count(self)) {
        _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    }
    return get(self, i);
}

/* Stores the hit in the ring, and starts the damage reaction when the last one is old enough. */
extern "C" s32 func_0061654C(Object *self, void *source, u32 mode, Hit *hit)
{
    Ring *ring = &self->ring;
    s32 accepted = func_0044BE58(ring, hit);
    /* matching device: the result stays in t7 until the common return. */
    register s32 result asm("t7") = 0;
    if (accepted) {
        ring->hits[ring->index] = *hit;
        self->ring.index = self->ring.index == 7 ? 0 : self->ring.index + 1;
        if (0.5f < func_0037A6E4(&self->timer)) {
            Name name(D_0071CD50);
            func_0037D820(&self->slot, &name);
            Part *part = &self->part;
            part->play(1);
            if (mode < 2) {
                Target *target = at(self, count(self) - 1);
                func_00616ACC(target, source, (Vec)func_0037A948());
            } else {
                u32 i = mode - 1000;
                if (i < count(self)) {
                    Target *target = get(self, i);
                    func_00616ACC(target, source, (Vec)func_0037A948());
                }
            }
            Timer start(0.0f);
            self->f2F0 = 0.0f;
            self->timer = start;
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
