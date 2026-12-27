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
void MonkeyBodyState_construct(Object *, Source *);
#else
void MonkeyBodyState_construct(Object *, Source *, s32);
#endif
s32 monkeyOptions_parse(s32);
void Matrix_construct(void *);
void senses_construct(void *, Source *, s32);
void monkeyEvents_construct(List *, Source *);
s32 navRange_find(Source *);
Link *MonkeyGadget_create(s32);
s32 monkeyModel_create(s32, u128, u128, Source *, bool);
void MonkeyFootSteps_construct(void *, s32);
void MonkeyBodyState_setLamp(Object *, s32, s32);
s32 NavGraph_findTriangle(s32, u128);
}

struct monkeyBody {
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

    monkeyBody(s32, u128, u128, Source *, s32, s32);
};

monkeyBody::monkeyBody(s32 a, u128 pos, u128 dir, Source *src, s32 b, s32 c)
{
    Object *o = new Object;
#ifdef VERSION_SCPS_15096
    MonkeyBodyState_construct(o, src);
#else
    MonkeyBodyState_construct(o, src, b);
#endif
    obj = o;
    w04 = a;
    source = src;
    flags = monkeyOptions_parse((s32)src);
    w10 = b;
    Matrices *m = new Matrices;
    Matrix_construct(&m->first);
    Matrix_construct(&m->second);
    m->b80 = false;
    m->b81 = false;
    m->w84 = 0;
    matrices = m;
    s32 *p = new s32;
    senses_construct(p, src, (flags >> 3) & 1);
    p20 = p;
    List *l = new List;
    monkeyEvents_construct(l, src);
    list = l;
    w28 = c;
    s32 value = navRange_find(src);
    s32 type = src->w3B8;
    w2C = value;
    link = MonkeyGadget_create(type);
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
    id = monkeyModel_create(a, pos, dir, src, !link);
    struct Handle { s32 fields[6]; };
    Handle *h = new Handle;
    MonkeyFootSteps_construct(h, id);
    p1C = h;
    MonkeyBodyState_setLamp(obj, id, w38);
    if (link)
        link->id = id;
    w30 = NavGraph_findTriangle(c, pos);
}

