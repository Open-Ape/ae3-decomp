#include "common.h"
#include "name_compare.h"

struct Name { u128 a, b; Name() {} Name(const Name &o) : a(o.a), b(o.b) {} };

struct Inner { u8 pad[0x20]; s32 f20; };
struct Self { Inner *p; };

extern "C" {
extern Name D_00714CD0;
extern char D_00714CF0[];
extern char D_00714CF8[];
void *getGameValues(void) throw();
Name Variables_getText(void *x, Name n) throw();
Name Octaword_fromText(const char *s) throw();
}

static inline bool operator==(const Name &x, const Name &y)
{
    return sameName(x.a, y.a) && sameName(x.b, y.b);
}

/* Takes over from the options whether sounds are heard from the camera or from the player. */
extern "C" void SoundConfig_updateListener(Self *self)
{
    Name r = Variables_getText(getGameValues(), D_00714CD0);
    if (r == Octaword_fromText(D_00714CF0)) {
        self->p->f20 = 0;
    } else if (r == Octaword_fromText(D_00714CF8)) {
        self->p->f20 = 1;
    }
}
