#include "common.h"

typedef struct {
    u8 pad0[0x40];
    void **begin;
    void **end;
    u8 pad48[4];
    u8 rng[0x10];
    s32 index;
} Mgr;

extern Mgr *D_006496D8;
extern u32 func_00512970(void *, f32);
extern u8 func_00512898(void *, void *, f32);

u8 func_002664FC(void *self, f32 f)
{
    Mgr *m = D_006496D8;

    if (m != 0) {
        s32 r;
        if (m->begin == m->end) {
            r = 0;
        } else {
            u32 i = func_00512970(m->rng, f);
            m->index = i;
            if (i < (u32)(m->end - m->begin)) {
                u8 *e = (u8 *)m->begin + i * 4;
                r = func_00512898(*(void **)e, self, f);
            } else {
                r = 0;
            }
        }
        return r;
    } else {
        return 0;
    }
}
