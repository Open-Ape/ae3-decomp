#include "common.h"

typedef struct Obj Obj;
typedef struct ObjVtbl {
    void *f[4];
    s32 (*fn)(Obj *, s32, void *, s32);
} ObjVtbl;
struct Obj {
    ObjVtbl *vt;
};

typedef struct {
    s32 pad0[3];
    s32 count;
} Ctx;

typedef struct {
    s64 key;
    s32 data[2];
} Entry;

s32 read_uleb128(s32 idx, Entry *out);
Obj *get_ttype_entry(Ctx *ctx, s64 key);

/* Reports whether a thrown type matches any type permitted by the function's exception specification. */
s32 check_exception_spec(Ctx *ctx, s32 arg, s64 n)
{
    Entry e;
    s32 i;
    Obj *o;

    i = ctx->count - (s32)n - 1;
    do {
        i = read_uleb128(i, &e);
        if (e.key == 0)
            return 0;
        o = get_ttype_entry(ctx, e.key);
    } while (o->vt->fn(o, arg, e.data, 1) == 0);
    return 1;
}
