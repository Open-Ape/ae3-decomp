#include "common.h"

/* The field names follow the three virtual calls and the copied points. */
typedef struct Path Path;
typedef struct Source Source;
typedef struct {
    void (*reset)(Source *, Path *);
    s128 (*point)(Source *, Path *);
    s32 (*advance)(Source *, Path *);
} Methods;
struct Source { Methods *vt; };
struct Path {
    s128 pos, start, prev, next, end, pad;
    f32 t, length;
    Source *source;
    u8 flag;
};
f32 func_001879E4(Path *, f32);

s32 func_00187B04(Path *p)
{
    if (!p->source)
        return 0;
    p->source->vt->reset(p->source, p);
    p->start = p->source->vt->point(p->source, p);
    if (!p->source->vt->advance(p->source, p))
        return 0;
    p->prev = p->start;
    p->pos = p->next = p->source->vt->point(p->source, p);
    if (!p->source->vt->advance(p->source, p))
        return 0;
    p->end = p->source->vt->point(p->source, p);
    p->length = func_001879E4(p, 0.0f);
    p->t = 0.0f;
    p->flag = 0;
    return 1;
}
