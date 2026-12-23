#include "common.h"

typedef struct Key {
    u128 name;
    u128 hash;
} Key;

typedef struct Obj {
    void *vtbl;
    u8 pad4[0xC];
    Key key;
} Obj;

extern u8 ScriptFunction_vtable[];
void Octaword_fromText(Key *k, const char *s);

void ScriptFunction_construct(Obj *o, const char *s) {
    Key k;

    o->vtbl = ScriptFunction_vtable;
    Octaword_fromText(&k, s);
    o->key = k;
}
