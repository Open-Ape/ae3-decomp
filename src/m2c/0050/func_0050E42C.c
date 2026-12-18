#include "common.h"

typedef struct { s128 a, b; f32 volume; } Params;
typedef struct { u8 pad[0x14]; f32 limit; } Request;
typedef struct { s32 handle; Request *request; Params params; } Entry;
typedef struct { u8 pad[0x80]; s128 id; } Owner;
typedef struct Callback Callback;
struct Callback {
    s32 (**methods)(Callback *, Request *, Params *);
};
typedef struct { void *table; Owner *owner; s32 pad; Callback *callback; void *cache; } Object;

extern void func_0025ECCC(void *);
extern void *func_0025ED50(void *, s32);
extern Entry *func_0025ED90(void *);
extern s32 func_0025E238(Params *, Request *, s32);
extern s32 func_0025E818(void *, s128, u8, f32);
extern s32 func_0037052C(s32);
extern s32 func_003704E8(s32);
extern void func_0035C5A0(char *);

void func_0050E42C(Object *self, Request *request, s32 arg)
{
    Params params;
    Entry *entry = 0;
    Params *p = &params;

    params.volume = 1.0f;
    if (self->cache) {
        func_0025ECCC(self->cache);
        entry = func_0025ED50(self->cache, (s32)request);
        if (!entry) {
            entry = func_0025ED90(self->cache);
            if (!entry)
                return;
            entry->request = request;
            if (!func_0025E238(&entry->params, request, arg))
                return;
        }
        params = entry->params;
    } else if (!func_0025E238(&params, request, arg)) {
        return;
    }
    if (self->callback->methods[0](self->callback, request, p)) {
        if (self->cache && request->limit >= 0.0f) {
            if ((u8)func_0037052C(entry->handle)) {
                func_003704E8(entry->handle);
                func_0035C5A0((char *)func_003704E8(entry->handle));
            } else {
                entry->handle = func_0025E818(p, self->owner->id, 1, p->volume);
            }
        } else {
            func_0025E818(p, self->owner->id, 0, p->volume);
        }
    }
}
