/* matching device: -fno-optimize-sibling-calls keeps the frame around the returned calls. */
#include "common.h"

struct Request {
    s32 flags;
    f32 time;
    s32 mode;
};
struct Actor {
    u8 pad0[0x45C];
    f32 elapsed;
    u8 pad460[0x834 - 0x460];
    f32 charge;
    u8 pad838[0x850 - 0x838];
    u8 crouched;
};
struct State;

extern "C" {
extern f32 D_00635488;
f32 func_00344DC4(Actor *);
s32 func_0033E6B8(Actor *);
s32 func_003439A0(Actor *, s32);
s32 func_00344E14(Actor *);
State *func_0033E804(Actor *, s32, f32, f32);
State *func_0033CE9C(Actor *, u8);
State *func_0033CE08(Actor *, s32);
State *func_0033F318(Actor *, s32, bool);
}
static inline bool has(s32 flags, s32 mask) { return flags & mask; }

/* Turns a button request into the next state of the actor, or returns NULL when none applies. */
extern "C" State *func_0033F41C(Actor *self, const Request &request)
{
    s32 flags = request.flags;
    bool ready = request.time >= 0.0f ? request.time <= func_00344DC4(self) : true;
    if (ready) {
        if (has(flags, 0x10) && func_0033E6B8(self)) {
            f32 zero = 0.0f;
            self->charge = zero;
            return func_0033E804(self, 2, 1.0f, zero);
        }
        if (has(flags, 8) && func_003439A0(self, 4))
            return func_0033F318(self, request.mode, has(flags, 0x40));
        if (has(flags, 4) && func_003439A0(self, 2)) {
            if (self->crouched)
                return func_0033CE9C(self, 1);
            if (self->elapsed >= D_00635488 * 2.0f)
                return func_0033CE08(self, request.mode);
        }
        if (has(flags, 0x20) && func_003439A0(self, 11))
            return func_0033CE9C(self, self->crouched);
    }
    if (has(flags, 2) || (has(flags, 1) && func_00344E14(self)))
        return func_0033F318(self, request.mode, has(flags, 0x40));
    return NULL;
}
