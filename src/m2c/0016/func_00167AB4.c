#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);

typedef struct V V; struct V { u8 pad[0xC]; void (*f)(V **, void *, f32); };
typedef struct { V *v; f32 len; f32 start; } A;
void func_00167AB4(A *a, void *context, f32 t) {
    if (a->len != 0.0f) {
        a->v->f(&a->v, context, (t - a->start) / a->len);
    }
}
