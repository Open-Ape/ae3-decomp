#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { a = o.a; b = o.b; }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Inner {
    u8 pad[0x40];
    Name f40;
    u8 f60;
    bool Is(const Name &n) const { return sameName(n.a, f40.a) && sameName(n.b, f40.b); }
    bool IsNot(const Name &n) const { return !Is(n); }
};
struct Self { Inner *p; };

extern "C" {
extern Name D_00714D00;
extern Name D_00714D20;
extern Name D_00714D40;
extern Name D_00714D60;
void *getGameValues(void) throw();
Name Variables_getText(void *x, Name n) throw();
s32 sg2_setOutputMode(s32) throw();
s32 sdpr2_setSurround(s32) throw();
}

/* Switches the sound output to stereo, mono or Dolby if the player has changed the option. */
extern "C" void SoundConfig_updateOutputMode(Self *self)
{
    Name r = Variables_getText(getGameValues(), D_00714D00);
    if (self->p->IsNot(r)) {
        Name a; a = D_00714D20;
        if (r == a) {
            self->p->f60 = 0;
            sg2_setOutputMode(2);
            sdpr2_setSurround(0);
        } else {
            Name b; b = D_00714D40;
            if (r == b) {
                self->p->f60 = 1;
                sg2_setOutputMode(1);
                sdpr2_setSurround(0);
            } else {
                Name c; c = D_00714D60;
                if (r == c) {
                    self->p->f60 = 0;
                    sg2_setOutputMode(2);
                    sdpr2_setSurround(1);
                }
            }
        }
        self->p->f40 = r;
    }
}
