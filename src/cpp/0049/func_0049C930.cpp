// func_0049C930: ScaleParam constructor (_ZN10ScaleParamC1ERK4NamePvffff) on the named base of func_0049C5CC
// (vtable D_006A5D10): sixteen float parameters (D_0063D5D0 table: target index, name, flag selecting a fixed
// range) bound to the target block, then four sub-blocks built by func_0049D384. Placeholder class names.
// Matching notes: the temporary's constructor takes the target block and the index and forms &t->v[idx]
// itself after the base constructor call (the index load stays before the call, the shift/add after it);
// the slot address is an integer (this + i * 0x50) so its stores are not proven distinct from the temporary;
// the name is read as (&D_0063D5D0->name)[i * 3]; Name::operator= copies its two u128 halves.
#include "common.h"

struct Name { u128 a, b; Name &operator=(const Name &o) { a = o.a; b = o.b; return *this; } };

extern "C" {
extern char D_006A5D10[];
extern char D_006A5D98[];
extern char D_006A5CA0[];
extern char D_006A5D60[];
extern char D_006A5EC8[];
extern char D_006CD608[];
extern char D_006CD648[];
Name Octaword_fromText(const char *s) throw();
s32 func_0049C5CC(void *self, const Name *n) throw();
s32 func_0049D170(void *self) throw();
s32 func_0049D1E0(void *self) throw();
s32 func_0049D2A8(void *self) throw();
s32 func_0049D384(void *self, const Name *n, void *t) throw();
s32 func_0049D1F0(void *self, const void *o) throw();
}

struct Entry {
    s32 idx;
    const char *name;
    u8 flag;
};
extern "C" Entry D_0063D5D0[];

struct Pair {
    u8 b[8];
};

struct Target {
    Pair p[4];
    f32 v[1];
};

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

struct FParam {
    void *vt;
    u8 pad4[0xC];
    Name name;
    bool b30;
    u8 pad31[3];
    s32 f34;
    f32 *target;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    FParam() : vt(D_006A5D98), name(Octaword_fromText(D_006CD608))
    {
        b30 = false;
        f34 = 0;
        vt = D_006A5CA0;
    }
    FParam(const Name &n) { func_0049C5CC(this, &n); }
    FParam &operator=(const FParam &o)
    {
        name = o.name;
        b30 = o.b30;
        f34 = o.f34;
        target = o.target;
        f3C = o.f3C;
        f40 = o.f40;
        f44 = o.f44;
        f48 = o.f48;
        return *this;
    }
};

struct ZParam : FParam {
    ZParam(const Name &n, Target *t, s32 idx, f32 a, f32 b, f32 c, f32 d) : FParam(n)
    {
        target = &t->v[idx];
        f3C = a;
        f40 = b;
        f44 = c;
        f48 = d;
        *target = d;
    }
    ~ZParam()
    {
        vt = D_006A5D60;
        func_0049D170(this);
    }
};

struct BElem;
typedef void (*BElemDtor)(BElem *self);
struct BElem {
    BElemDtor *vt;
    u8 pad[0x3C];
};

struct BTemp {
    void *vt;
    u8 pad[0x3C];
    BElem arr[3];
    u8 m100[0x40];
    void destroy() __attribute__((always_inline));
};

inline void BTemp::destroy()
    {
    BElem *p = (BElem *)m100;
    vt = D_006A5EC8;
    func_0049D1E0(p);
    if (arr != 0) {
        for (;;) {
            if (arr == p)
                break;
            p--;
            (*p->vt)(p);
        }
    }
    vt = D_006A5D98;
}


static inline const Name *addrN(const Name &x) { return &x; }

struct BTempBuf {
    u128 q[0x14];
};

struct BParam {
    u8 raw[0x140];
    BParam() { func_0049D2A8(this); }
    BParam &operator=(const BTemp &o) { func_0049D1F0(this, &o); return *this; }
};

struct Head {
    void *vt;
    u8 pad4[0x34];
    Target *target;
    u8 pad3C[4];
    Head(const Name *n, Target *t)
    {
        func_0049C5CC(this, n);
        target = t;
        vt = D_006A5D10;
    }
};

struct Obj {
    Head h;
    FParam arr[16];
    BParam b[4];
    void set0(const FParam &o)
    {
        arr[0].name = o.name;
        arr[0].b30 = o.b30;
        arr[0].f34 = o.f34;
        arr[0].target = o.target;
        arr[0].f3C = o.f3C;
        arr[0].f40 = o.f40;
        arr[0].f44 = o.f44;
        arr[0].f48 = o.f48;
    }
    Obj(const Name *n, Target *t, f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
    void init1(Target *t, f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
    void init2(Target *t) __attribute__((always_inline));
};

inline void Obj::init1(Target *t, f32 x, f32 y, f32 z, f32 w)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        f32 a = x, b2 = y, c = z;
        if (D_0063D5D0[i].flag) {
            a = 0.0f;
            b2 = 1.0f;
            c = 0.01f;
        }
        u32 slot = (u32)this + i * 0x50;
        const char *nm = (&D_0063D5D0->name)[i * 3];
        ((Obj *)slot)->set0(ZParam(Octaword_fromText(nm), t, D_0063D5D0[i].idx, a, b2, c, w));
    }
}

inline void Obj::init2(Target *t)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        BTempBuf buf;
        BTemp *tmp = (BTemp *)&buf;
        func_0049D384(tmp, addrN(Octaword_fromText(D_006CD648)), &t->p[i]);
        func_0049D1F0(&b[i], tmp);
        tmp->destroy();
    }
}

inline Obj::Obj(const Name *n, Target *t, f32 x, f32 y, f32 z, f32 w) : h(n, t)
{
    init1(t, x, y, z, w);
    init2(t);
}

extern "C" void func_0049C930(Obj *self, const Name *n, Target *t, f32 x, f32 y, f32 z, f32 w)
{
    new (self, Place()) Obj(n, t, x, y, z, w);
}
