#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

/* A name is two quadwords. */
struct Name { u128 a, b; };

extern "C" s128 D_0071DAB0; /* "player" */
struct Object {
    void *(**vt)(Object *, s128);
};
static inline PlayerPart *player(Object *o) { return (PlayerPart *)o->vt[2](o, D_0071DAB0); }
struct Self {
    u8 pad[0xC];
    bool fC, fD, fE;
    u64 f10;
    u8 pad18[8];
    Name name;
    u8 handle[0x10];
};

extern "C" {
void pads_stopVibration(Self *);
void EntityKinds_constructFromFour(s32 *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Object *getPlayer();
void StationCommentSlot_startIfNew(void *, const Name &);
Name Octaword_fromText(const char *);
void *getGameValues();
s32 Variables_getNumber(void *, const Name &);
void StationCommentSlot_add(void *, const char *, const char *);
extern const char D_0071D5C8[], D_0071D5F0[], D_0071DDB0[], D_0071D288[], D_0071DDC0[];
}

static inline bool hasName(const Self *s)
{
    s32 none = emptyName(s->name.a) && emptyName(s->name.b);
    return none ^ 1;
}
static inline bool named(const Self *s, const Name &k)
{
    return sameName(s->name.a, k.a) && sameName(s->name.b, k.b);
}
static inline bool missing(void *x, const Name &n)
{
    s32 r = (u8)Variables_getNumber(x, n);
    return r ^ 1;
}

extern "C" void ScreenLauncherEvent_start(Self *self)
{
    bool on = true;
    pads_stopVibration(self);
    self->fC = false;
    self->fD = false;
    self->fE = false;
    self->f10 = 0;
    s32 a;
    EntityKinds_constructFromFour(&a, 1, 2, 5, 0);
    entities_setRunningKinds(a);
    Object *o = getPlayer();
    PlayerPart *p = player(o);
    p->hold(true, 0);
    const Name &name = self->name;
    if (hasName(self)) {
        StationCommentSlot_startIfNew(self->handle, name);
        if (named(self, Octaword_fromText(D_0071D5C8))) {
            void *x = getGameValues();
            if (missing(x, Octaword_fromText(D_0071DDB0))) {
                StationCommentSlot_add(self->handle, D_0071D288, D_0071DDC0);
                self->fD = on;
                self->fE = on;
            }
        } else if (named(self, Octaword_fromText(D_0071D5F0))) {
            self->fD = on;
        }
    }
}
