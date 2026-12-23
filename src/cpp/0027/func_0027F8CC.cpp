#include "m2c_ee_packed.h"

/* matching device: reduce the four EE equality lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted = ~(u64)packed;
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

/* Layout inferred from the name lookup, the element allocation and the vector append. */
struct SceneName {
    s128 lo, hi;
    bool matches(const SceneName &rhs) const {
        return equal(lo, rhs.lo) && equal(hi, rhs.hi);
    }
    const char *text() const { return (const char *)this; }
};
struct SceneMatrix { s128 row[4]; };
struct SceneInit { s32 count, flags; };
struct SceneItem {
    SceneName name;
    u8 pad20[0x14];
    u8 active;
    u8 pad35[0x8B];
    s128 value;
    u8 padD0[0x44];
    s32 type;
};
struct SceneVector { SceneItem **begin, **finish, **end; };
struct SceneSet { SceneVector first, second; };
struct SceneOwner { u8 pad[0x24]; SceneSet *items; };
struct SceneTable;

extern "C" {
extern SceneName D_006EDB30, D_006EDB50, D_006EDB70;
extern const char D_006EDB90[], D_006EDB98[], D_006EDBB0[], D_006EDBC0[], D_006EDBD8[], D_006EDBF0[];
void func_00267888(SceneItem *);
SceneTable *func_00253074();
s32 func_00253260(SceneTable *, const SceneName &);
s32 func_0025341C(SceneTable *, s32);
bool func_00267C24(SceneItem *, const SceneInit &);
s32 func_00253474(SceneTable *, s32);
s32 func_00253390(SceneTable *, s32, s32);
u8 func_00267D2C(SceneItem *, s32, s32, s32);
void func_0025343C(SceneTable *, s32, s32, f32 *, f32 *);
void func_00267DC0(SceneItem *, s32, f32, f32);
void *func_002689E8(SceneItem *, s32);
s128 func_002536B0(void *);
SceneName *func_0051C854(SceneSet *, const SceneName &);
s32 func_00267F8C(SceneItem *, const SceneMatrix &);
s32 func_00253500(SceneTable *, s32, const SceneName &, SceneName &);
void func_002815E8(SceneOwner *, const SceneName &, const SceneName &, const SceneName &);
void func_0028165C(SceneOwner *, const SceneName &, const SceneName &, const SceneName &, s32, const SceneName &, s32, s32);
void Octaword_fromText(SceneName *, const char *);
s32 func_0026B660(SceneItem *);
void func_004854C4(SceneVector *, SceneItem **, SceneItem *const &);
void func_0048546C(SceneVector *, SceneItem *const &);
int sprintf(char *, const char *, ...);
int atoi(const char *);
}

extern "C" SceneItem *func_0027F8CC(SceneOwner *self, const SceneName &name, const SceneMatrix &matrix, s32 mode)
{
    SceneInit init;
    /* matching device: keep the stack copy of the returned quadword. */
    volatile s128 value;
    SceneName unique;
    char buffer[64];
    SceneName result, key, target, number, query, key2, key3, option, key4;
    f32 x, y;
    SceneItem *item = new SceneItem;
    func_00267888(item);
    SceneTable *table = func_00253074();
    s32 index = func_00253260(table, name);
    s32 count = func_0025341C(table, index);
    init.count = count;
    init.flags = 0;
    func_00267C24(item, init);
    item->type = func_00253474(table, index);
    for (s32 i = 0; i < count; ++i) {
        func_00267D2C(item, i, func_00253390(table, index, i), 0);
        func_0025343C(table, index, i, &x, &y);
        func_00267DC0(item, i, x, y);
    }
    s32 suffix = 1;
    s128 initial = func_002536B0(func_002689E8(item, 0));
    s128 lo = name.lo, hi = name.hi;
    /* matching device: load both halves of the name before the interleaved stores. */
    asm("" :: "r"(lo), "r"(hi) : "memory");
    value = initial;
    /* matching device: keep the low half between the two copies of the value. */
    (volatile s128 &)unique.lo = lo;
    item->value = initial;
    unique.hi = hi;
    while (func_0051C854(self->items, unique)) {
        sprintf(buffer, D_006EDB90, name.text(), suffix++);
        Octaword_fromText(&result, buffer);
        unique = result;
    }
    item->name = unique;
    func_00267F8C(item, matrix);
    key = D_006EDB30;
    if (func_00253500(table, index, key, result)) {
        target = D_006EDB50;
        if (result.matches(target))
            item->active = 0;
    }
    query = D_006EDB70;
    if (func_00253500(table, index, query, target))
        func_002815E8(self, unique, unique, target);

    for (s32 i = 0; ; ++i) {
        sprintf(buffer, D_006EDB98, i);
        Octaword_fromText(&query, buffer);
        if (!func_00253500(table, index, query, target))
            break;
        sprintf(buffer, D_006EDBB0, i);
        Octaword_fromText(&key2, buffer);
        if (!func_00253500(table, index, key2, key))
            continue;
        sprintf(buffer, D_006EDBC0, i);
        Octaword_fromText(&key3, buffer);
        if (!func_00253500(table, index, key3, number))
            continue;
        s32 a = 0, b = 0;
        sprintf(buffer, D_006EDBD8, i);
        Octaword_fromText(&key4, buffer);
        if (func_00253500(table, index, key4, option))
            a = atoi(option.text());
        sprintf(buffer, D_006EDBF0, i);
        Octaword_fromText(&key4, buffer);
        if (func_00253500(table, index, key4, option))
            b = atoi(option.text());
        func_0028165C(self, unique, unique, key, atoi(number.text()), target, a, b);
    }

    if (mode == 1) {
        SceneSet *v = self->items;
        SceneVector *out = &v->second;
        SceneItem *copy = item;
        if (v->second.finish != v->second.end) {
            if (v->second.finish)
                *v->second.finish = copy;
            ++v->second.finish;
        } else {
            func_004854C4(out, v->second.finish, copy);
        }
    } else {
        SceneVector *v = &self->items->first;
        SceneItem *copy = item;
        func_0048546C(v, copy);
    }
    func_0026B660(item);
    return item;
}
