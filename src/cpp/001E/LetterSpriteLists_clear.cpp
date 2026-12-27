// LetterSpriteLists_clear: calls LetterSpriteList_clear on every element of a std::vector of handles (vector at this+4).
// goto loop entered at its test (no loop notes); bb-reorder puts the exit right after the test.
#include "common.h"

#ifdef VERSION_SCPS_15096
extern "C" void *memmove(void *, const void *, unsigned int);
struct Items {
    s32 *begin, *end, *limit;
};
#else
extern "C" s32 LetterSpriteList_clear(s32);
#endif

struct Vec001EABC8 {
    s32 unk0;
#ifdef VERSION_SCPS_15096
    Items **_M_start;
    Items **_M_finish;
    u32 size() const { return u32(_M_finish - _M_start); }
    Items *&operator[](u32 n) { return *(_M_start + n); }
#else
    s32 *_M_start;
    s32 *_M_finish;
    u32 size() const { return u32(_M_finish - _M_start); }
    s32 &operator[](u32 n) { return *(_M_start + n); }
#endif
};

extern "C" void LetterSpriteLists_clear(Vec001EABC8 *p) {
    u32 i = 0;
    goto test;
body:
#ifdef VERSION_SCPS_15096
    {
        Items *items = (*p)[i++];
        s32 *first = items->begin;
        s32 *last = items->end;
        memmove(first, last, 0);
        items->end -= ((char *)last - (char *)first) >> 2;
    }
#else
    LetterSpriteList_clear((*p)[i++]);
#endif
test:
    if (i < p->size()) {
        goto body;
    }
}
