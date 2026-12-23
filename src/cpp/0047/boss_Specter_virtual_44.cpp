// Boss phase hook: switches the "Laser" and "ShildSp" parts to state 2 when they exist, resets two timers and
// picks the next state from the current one (8: by remaining ratio, else 8 unless already 9).
// The same code exists twice (0x00478754 and 0x0047886C), each behind its own this-adjusting thunk.
#include "common.h"
struct Name {
    u128 a, b;
};
struct boss_Specter {
    u8 pad00[0x58];
    s32 state;
    u8 pad5C[0x84];
    u8 *fE0;
    u8 padE4[0x13BC];
    u8 timerA[0x80];
    u8 timerB[0xB04];
    f32 left;
    u8 pad2028[4];
    f32 total;
};
extern "C" {
Name Octaword_fromText(const char *) throw();
void *entities_find_0020B130(const Name &);
void func_001043E8(void *, s32, s32);
void func_0010CD9C(void *);
void func_0010EFE0(u8 *, const char *);

static inline void StopPart(const char *name)
{
    void *part = entities_find_0020B130(Octaword_fromText(name));
    if (part)
        func_001043E8(part, 2, 1);
}

void boss_Specter_virtual_44(boss_Specter *self)
{
    StopPart("Laser");
    StopPart("ShildSp");
    func_0010CD9C(self->timerB);
    func_0010CD9C(self->timerA);
    if (self->state == 8) {
        if (self->left / self->total > 0.0f)
            func_001043E8(self, 10, 1);
        else
            func_0010EFE0(self->fE0, "DamageEx2");
    } else if (self->state != 9) {
        func_001043E8(self, 8, 1);
    }
}
}
