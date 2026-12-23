#include "common.h"

/* Layout inferred from the name lookup, the element allocation and the vector append. */
struct SceneName {
    s128 lo, hi;
};
struct SceneMatrix { s128 row[4]; };
struct SceneInit { s32 count, flags; };
struct SceneItem {
    SceneName name;
    u8 pad20[0xA0];
    s128 value;
    u8 padD0[0x50];
};
struct SceneVector;
extern "C" void func_0048546C(SceneVector *, SceneItem *const &);
struct SceneVector {
    SceneItem **begin, **finish, **end;
    void add(SceneItem *item) { func_0048546C(this, item); }
};
struct SceneSet { SceneVector first, second; };
struct SceneOwner { u8 pad[0x24]; SceneSet *items; };
struct SceneTable;

extern "C" {
extern const char D_006EDB90[];
void func_00267888(SceneItem *);
SceneTable *func_00253074();
s32 func_00253260(SceneTable *, const SceneName &);
bool func_00267C24(SceneItem *, const SceneInit &);
s32 func_00253390(SceneTable *, s32, s32);
u8 func_00267D2C(SceneItem *, s32, s32, s32);
bool func_00267DC0(SceneItem *, s32, f32, f32);
void *func_002689E8(SceneItem *, s32);
s128 func_002536B0(void *);
SceneName *func_0051C854(SceneSet *, const SceneName &);
s32 func_00267F8C(SceneItem *, const SceneMatrix &);
void Octaword_fromText(SceneName *, const char *);
s32 func_0026B660(SceneItem *);
int sprintf(char *, const char *, ...);
}

extern "C" SceneItem *func_0027FD74(SceneOwner *self, const SceneName &name, const SceneName &far, const SceneMatrix &matrix, s32 mode)
{
    SceneInit init;
    SceneItem *item = new SceneItem;
    func_00267888(item);
    SceneTable *table = func_00253074();
    init.count = 2;
    init.flags = 0;
    func_00267C24(item, init);
    s32 index = func_00253260(table, name);
    func_00267D2C(item, 0, func_00253390(table, index, 0), 0);
    func_00267DC0(item, 0, 0.0f, 200.0f);
    s32 suffix = 1;
    index = func_00253260(table, far);
    func_00267D2C(item, 1, func_00253390(table, index, 0), 0);
    func_00267DC0(item, 1, 200.0f, 5000.0f);
    s128 initial = func_002536B0(func_002689E8(item, 0));
    /* matching device: volatile keeps the stack copies of the value and of the name in order. */
    volatile s128 value;
    SceneName unique;
    s128 lo = name.lo, hi = name.hi;
    /* matching device: load both halves of the name before the interleaved stores. */
    asm("" : "+r"(initial) : "r"(lo), "r"(hi));
    value = initial;
    (volatile s128 &)unique.lo = lo;
    item->value = initial;
    (volatile s128 &)unique.hi = hi;
    while (func_0051C854(self->items, unique)) {
        char buffer[64];
        sprintf(buffer, D_006EDB90, &name, suffix++);
        SceneName result;
        Octaword_fromText(&result, buffer);
        unique = result;
    }
    item->name = unique;
    func_00267F8C(item, matrix);
    if (mode == 1)
        self->items->second.add(item);
    else
        self->items->first.add(item);
    func_0026B660(item);
    return item;
}
