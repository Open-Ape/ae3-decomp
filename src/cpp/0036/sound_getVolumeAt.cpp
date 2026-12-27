#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 a, b; };

struct Range {
    u8 b0;
    f32 lo;
    f32 hi;
    s32 off;
};

extern "C" {
Range *sound_getDefaultRange(void) throw();
f32 sound_getListenerDistance(Range *, u128) throw();
void *getGameValues(void) throw();
s32 Octaword_fromText(void *, const char *) throw();
s32 Variables_getNumber(void *, const Name *) throw();
}

/* pmaxw / pminw on two ints and the low word of the result (sll x,x,0), as in DebugMenuState_moveUp (debug_menu_window.cpp)
   and Screen_present (src/game/screen/screen.cpp): no C form gives these instructions */
static inline v4si PMaxW(s32 a, s32 b)
{
    v4si r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "0"(a), "r"(b));
    return r;
}

static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

/* sound-effect volume for a source at pos: the "se_volume" option scaled to 0..128, faded out linearly between
   the range's lo and hi distance (static default range when r is null) */
extern "C" s32 sound_getVolumeAt(Range *r, u128 pos)
{
    Name n;
    void *obj;
    f32 vol;
    s32 v;
    f32 d, span, dist;
    s32 w;
    union { s32 i; f32 f; } u;

    if (r == 0) {
        r = sound_getDefaultRange();
    }
    obj = getGameValues();
    Octaword_fromText(&n, "se_volume");
    u.i = Variables_getNumber(obj, &n);
    vol = u.f;
    v = (s32)((vol * 128.0f >? 0.0f) <? 128.0f);
    if (r->off == 0) {
        d = sound_getListenerDistance(r, pos);
        if (d < r->lo) {
            return v;
        }
        if (r->hi < d) {
            return 0;
        }
        span = r->hi - r->lo;
        dist = d - r->lo;
        w = (s32)((1.0f - dist / span) * vol * 128.0f);
        return GetXi(PMinW(GetXi(PMaxW(w, 0)), 0x80));
    }
    return v;
}
