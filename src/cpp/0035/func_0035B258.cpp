#include "common.h"

typedef unsigned int size_t;

struct Name {
    char s[32];
} __attribute__((aligned(16)));

struct Range {
    bool on;
    f32 lo;
    f32 hi;
    s32 off;
    Range() {
        on = true;
        lo = 20.0f;
        hi = 500.0f;
        off = 0;
    }
};

struct Owner {
    s32 list[3];
    s32 pad[3];
    s32 bank;
};

struct Self {
    Owner *owner;
};

struct Elem {
    Name name;
    u8 pad20[0x40];
    f32 hi;
    f32 lo;
    s32 off;
    s32 bank;
    s32 pad70;
    s32 request;
};

struct Desc {
    s32 a, b, c;
    bool positional;
    u128 position;
    bool x20;
    s32 volume;
    Name name;
    Range *range;
    bool force;
    f32 pitch;
    u8 loop;
    u8 pad60[0x20];
};

struct Obj;

extern "C" {
extern Self *D_00697D4C;
extern s32 D_00697F90;
extern const char D_00713AF8[], D_00713B38[], D_00713B68[], D_00713BA0[];
void *_Znwj(size_t);
s32 func_00366BB8(const Name *n) throw();
s32 func_0035BD30(const Name *n) throw();
s32 func_00365F78(const Name *n) throw();
s32 func_00366B48(const Name *n) throw();
s32 func_00365EE0(const Name *n) throw();
bool func_00366C64(const Name *n) throw();
s32 func_0035B0A8(Self *self, const Name &k) throw();
Name func_00366038(const Name &n) throw();
Elem *func_0035B010(Self *self, const Name *n) throw();
s32 func_00363DC8(Range *r, u128 pos) throw();
s32 func_0035AC60(s32 a) throw();
Desc func_005B514C(s32 a, s32 b, s32 c, Name n) throw();
void func_0035C7EC(Obj *o, const Desc &d) throw();
s32 func_00370488(Obj *o) throw();
s32 func_0037052C(s32 h) throw();
s32 func_003704E8(s32 h) throw();
void func_005B5534(Owner *list, const s32 &h) throw();
void func_001E0D74(s32 a, const char *fmt, ...) throw();
void func_0035AF20(Self *self, Name n, s32 c) throw();
}

extern "C" s32 func_0035B258(Self *self, Name name, u128 pos, Range *range, bool x20, bool force, f32 pitch) {
    s32 loop = func_00366BB8(&name);
    if (!loop) {
        if (func_0035BD30(&name))
            return 0;
        if (func_00365F78(&name))
            return 0;
        if (func_00366B48(&name))
            return 0;
    }
    if (func_00365EE0(&name))
        return func_0035B0A8(D_00697D4C, name);
    Name alt = func_00366038(name);
    Elem *e;
    if (func_0035B010(self, &alt))
        e = func_0035B010(self, &alt);
    else
        e = func_0035B010(self, &name);
    Range own;
    if (!range && e) {
        range = &own;
        own.lo = e->lo;
        own.off = e->off;
        own.hi = e->hi;
    }
    s32 volume = func_00363DC8(range, pos);
    if (!force && volume <= 0) {
        bool drop = false;
        if (loop) {
            func_001E0D74(func_003704E8(D_00697F90), D_00713AF8, &name);
        } else {
            drop = true;
            func_001E0D74(func_003704E8(D_00697F90), D_00713BA0, &name);
        }
        if (drop)
            return 0;
    }
    if (volume <= 0 && func_00366C64(&name))
        return 0;
    if (e) {
        Desc d = func_005B514C(func_0035AC60(self->owner->bank), e->bank, e->request, e->name);
        d.range = range;
        d.x20 = x20;
        d.volume = volume;
        d.loop = loop;
        if (d.loop && d.volume < 2)
            d.volume = 1;
        d.position = pos;
        d.positional = true;
        d.pitch = pitch;
        d.force = force;
        Obj *o = (Obj *)_Znwj(0xD0);
        func_0035C7EC(o, d);
        s32 h = func_00370488(o);
        if ((u8)func_0037052C(h))
            func_005B5534(self->owner, h);
        func_001E0D74(func_003704E8(D_00697F90), D_00713B38, e, e->bank, e->request, volume);
        func_0035AF20(self, e->name, volume);
        return h;
    }
    func_001E0D74(func_003704E8(D_00697F90), D_00713B68, &name);
    return 0;
}
