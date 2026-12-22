#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 Splat(f32 x)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

struct Source {
    u8 pad0[0x36C];
    f32 f36C;
    u8 pad370[0x48];
    s32 w3B8;
};

struct Object {
    u8 pad0[0xD0];
    f32 fD0;
    u8 padD4[0xC];
#ifndef VERSION_SCPS_15096
    void *owner; /* the older class has no owner and no third handle behind it */
    u8 padE4[0xC];
#endif
    u8 padF0[0x50];
};

struct Matrix { u128 rows[4]; };
struct Matrices {
    Matrix first, second;
    bool b80, b81;
    s32 w84;
};
struct List { void *entries; s32 count; };
struct Link { s32 type, id; };

extern "C" {
#ifdef VERSION_SCPS_15096
void func_005637E4(Object *, Source *);
#else
void func_005637E4(Object *, Source *, s32);
#endif
s32 func_0030F318(s32);
void func_00441F40(void *);
void func_00316620(void *, Source *, s32);
void func_00311B8C(List *, Source *);
s32 func_0021F9B4(Source *);
Link *func_00317408(s32);
s32 func_0030EF74(s32, u128, u128, Source *, bool);
void func_00314B40(void *, s32);
void func_005638F4(Object *, s32, s32);
s32 func_0021D898(s32, u128);
}

struct B_0030F74C {
    Object *obj;
    s32 w04;
    Source *source;
    s32 flags, w10, id;
    Matrices *matrices;
    void *p1C, *p20;
    List *list;
    s32 w28, w2C, w30;
    Link *link;
    s32 w38;
    bool b3C;
    s32 w40;
    f32 f44, f48, f4C;
    bool b50, b51, b52;
    u128 vector;
    f32 f70;

    B_0030F74C(s32, u128, u128, Source *, s32, s32);
};

B_0030F74C::B_0030F74C(s32 a, u128 pos, u128 dir, Source *src, s32 b, s32 c)
{
    Object *o = new Object;
#ifdef VERSION_SCPS_15096
    func_005637E4(o, src);
#else
    func_005637E4(o, src, b);
#endif
    obj = o;
    w04 = a;
    source = src;
    flags = func_0030F318((s32)src);
    w10 = b;
    Matrices *m = new Matrices;
    func_00441F40(&m->first);
    func_00441F40(&m->second);
    m->b80 = false;
    m->b81 = false;
    m->w84 = 0;
    matrices = m;
    s32 *p = new s32;
    func_00316620(p, src, (flags >> 3) & 1);
    p20 = p;
    List *l = new List;
    func_00311B8C(l, src);
    list = l;
    w28 = c;
    s32 value = func_0021F9B4(src);
    s32 type = src->w3B8;
    w2C = value;
    link = func_00317408(type);
    w38 = 0;
    f44 = src->f36C;
    f48 = obj->fD0;
    f4C = 0;
    vector = Splat(f4C);
    f70 = f4C;
    b3C = false;
    w40 = 0;
    b50 = false;
    b51 = false;
    b52 = false;
    id = func_0030EF74(a, pos, dir, src, !link);
    struct Handle { s32 fields[6]; };
    Handle *h = new Handle;
    func_00314B40(h, id);
    p1C = h;
    func_005638F4(obj, id, w38);
    if (link)
        link->id = id;
    w30 = func_0021D898(c, pos);
}

