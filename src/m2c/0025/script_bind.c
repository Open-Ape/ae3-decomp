#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct Handler Handler;
typedef struct {
    s32 (*call)(Handler *, void *);
} HandlerVtbl;
struct Handler {
    HandlerVtbl *vt;
};

const char *lua_tostring(void *, s32);
void Octaword_fromText(Name *, const char *);
Handler *func_0036D6F4(void *, Name *);

extern u8 *D_00649680;

s32 script_bind(void *L)
{
    Name name;
    u8 *table = D_00649680;
    Handler *h;
    Octaword_fromText(&name, lua_tostring(L, -10002));
    h = func_0036D6F4(table + 4, &name);
    return h->vt->call(h, L);
}

