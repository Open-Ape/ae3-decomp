// monkey_BailoutProcess_update: request-poll sibling of monkey_BlowupProcess_update. On first use creates the request at +8, either through
// monkeyProcess_createNormal (no source object at +0x10) or through monkeyProcess_createJump with the object's quad at +0x20 and the
// D_00704E50 name (then the D_00704E70 name and monkeyBody_setMood when +0x1C is set); then polls it through
// monkeyTask_update and, when finished, releases the source object and returns monkeyProcess_update's result.
#include "common.h"

struct Name {
    s128 a, b;
};
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Src {
    u8 pad[0x20];
    u128 q;
};
struct X {
    int unk0;
    void *owner;
    Holder h;
    Src *src;
    int arg14;
    int arg18;
    bool flag;
};
extern const Name D_00704E50;
extern const Name D_00704E70;
extern "C" Obj *monkeyProcess_createNormal(void *, int, int, int, int);
extern "C" int monkeyJump_find(const Name &);
extern "C" u128 MonkeyGround_find(void *, u128);
extern "C" Obj *monkeyProcess_createJump(void *, u128, int);
extern "C" int sound_play(const Name &);
extern "C" void monkeyBody_setMood(void *, int);
extern "C" void monkeyBody_findTriangle(void *, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" int monkey_BailoutProcess_update(X *self, int flags)
{
    Holder *h = &self->h;
    void *owner = self->owner;
    if (self->h.p == 0) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        if (self->src) {
            int id = monkeyJump_find(Name(D_00704E50));
            char buf[32];
            Obj *n = monkeyProcess_createJump(owner, MonkeyGround_find(buf, self->src->q), id);
            delete self->h.p;
            self->h.p = n;
            if (self->flag) {
                sound_play(Name(D_00704E70));
                monkeyBody_setMood(owner, 2);
            }
        } else {
            Obj *n = monkeyProcess_createNormal(owner, 0, self->arg14, self->arg18, self->flag ? 2 : 1);
            delete self->h.p;
            self->h.p = n;
        }
    }
    if (monkeyTask_update(h, flags, 0, 0)) {
        if (self->src) {
            monkeyBody_findTriangle(owner, 0);
            self->src = 0;
        }
        return monkeyProcess_update(self, flags);
    }
    return 0;
}
