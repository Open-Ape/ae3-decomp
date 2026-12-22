#include "common.h"

typedef f32 (*Ease)(f32);

typedef struct {
    f32 time;
    f32 length;
    Ease ease;
    f32 value;
    f32 from;
    f32 to;
} Tween;

f32 func_003318A0(void *, f32);

f32 func_003318E0(Tween *t, f32 argf0) {
    Ease ease = t->ease;

    if (ease == NULL)
        return t->value;
    {
        f32 x = func_003318A0(t, argf0);
        return t->from + (t->to - t->from) * ease(x);
    }
}
