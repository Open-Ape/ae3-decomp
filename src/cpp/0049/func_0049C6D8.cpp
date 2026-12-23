// Constructor of the tracker parameters: four named values (minimum, maximum and the two rates) bound to the target
// block, and the function block that owns the target. It is the small sibling of the scale parameters in
// func_0049C930.cpp. The names of the helper types are placeholders.
// Matching notes: the temporary parameter forms &target->v[index] after its base constructor call; the slot address
// is an integer (this + i * 0x50) so its stores are not proven distinct from the temporary.
#include "common.h"

struct Name { u128 a, b; Name &operator=(const Name &o) { a = o.a; b = o.b; return *this; } };

extern "C" {
extern char D_006A5D38[];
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
};
extern "C" Entry D_0063D5B0[];

struct Pair {
    u8 b[8];
};

struct Target {
    Pair p;
    f32 v[1];
};

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

struct ParamData {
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
};

struct FParam : ParamData {
    FParam()
    {
        vt = D_006A5D98;
        new (&name, Place()) Name(Octaword_fromText(D_006CD608));
        b30 = false;
        f34 = 0;
        vt = D_006A5CA0;
    }
    FParam(const Name &n) { func_0049C5CC(this, &n); }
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

struct BTempBuf {
    u128 q[0x14];
};

struct BParam {
    u8 raw[0x140];
    BParam() { func_0049D2A8(this); }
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
        vt = D_006A5D38;
    }
};

// The named head and its four values. The head is built first; the address of the first value is taken before that.
struct ParamGroup {
    Head h;
    ParamData arr[4];
    ParamGroup(const Name *n, Target *t, ParamData *first) : h(n, t)
    {
        s32 i = 3;
        ParamData *p;
        /* matching device: an empty statement that keeps the start of the list and the loop pointer apart. The start then
           holds s0 across the head constructor, which stops the target argument from preferring s0. */
        __asm__ __volatile__("" : "=r"(p) : "0"(first));
        for (; i != -1; i--) {
            new (p, Place()) FParam;
            p++;
        }
    }
};

class TrackerParam : ParamGroup {
    BParam b[1];

    void copy(const ParamData &o)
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

    void setValues(Target *target, f32 x, f32 y, f32 z, f32 w)
    {
        for (s32 i = 0; i < 4; i++) {
            u32 slot = (u32)this + i * 0x50;
            const Entry *table = D_0063D5B0;
            const char *name = (&D_0063D5B0->name)[i * 2];
            ((TrackerParam *)slot)->copy(ZParam(Octaword_fromText(name), target, table[i].idx, x, y, z, w));
        }
    }

public:
    TrackerParam(const Name &n, void *t, f32 x, f32 y, f32 z, f32 w);
};

TrackerParam::TrackerParam(const Name &n, void *t, f32 x, f32 y, f32 z, f32 w) : ParamGroup(&n, (Target *)t, arr)
{
    setValues((Target *)t, x, y, z, w);
    Name name = Octaword_fromText(D_006CD648);
    BTempBuf buf;
    BTemp *tmp = (BTemp *)&buf;
    func_0049D384(tmp, &name, &((Target *)t)->p);
    func_0049D1F0(&b[0], tmp);
    tmp->destroy();
}
