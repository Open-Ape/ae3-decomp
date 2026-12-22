// func_001EB964: creates and registers a resource object for a path (C++, GCC 3.2 libstdc++ COW std::string and
// std::map<std::string, Obj *> at D_0063F96C+4, placeholder names). Splits the path on '/', takes the last part as
// the name and func_001EB79C(name) as the base; returns 0 if the path is already in the map, otherwise news a
// 0x30-byte Obj, stores it in map[path], sets its name, loads "<prefix>name" (and for one group of names also
// "<prefix>base") through the archive manager with the pool chosen by comparing the name against fixed strings,
// assigns an id from the global counter and returns the object.
// Remaining difference: retail ends with an unreachable `jr ra; nop` after the last branch (8 bytes, size
// 0xAB0 vs 0xAA8 here); everything before it is identical. The same dead tail appears in 10 other unmatched
// functions (e.g. func_0036F06C, whose code is otherwise reproduced exactly by a plain switch) and could not be
// produced from source with this compiler.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} } __attribute__((aligned(16)));
struct Rep;
struct Str;
extern "C" {
void func_00626FB0(Str *a, const Str *b) throw();
void func_00627128(Str *s, const char *str, const Alloc &a) throw();
void func_00626D48(Rep *r, const Alloc &a) throw();
void func_00626C70(const Alloc *a) throw();
void func_00626C68(void *a) throw();
Str *func_00627718(Str *a, const Str &b) throw();
s32 func_00627E60(const Str *a, const Str *b) throw();
s32 memcmp(const void *a, const void *b, size_t n) throw();
extern char D_0072BFB4;
}

struct Rep { s32 len, cap, ref; void dispose(const Alloc &a) { func_00626D48(this, a); func_00626C70(&a); } };
struct Hider { char *p; ~Hider() { func_00626C68(this); } };
struct Str {
    Hider h;
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, a); }
    Str(const Str &o) { func_00626FB0(this, &o); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
    Str &operator=(const Str &o) { func_00627718(this, o); return *this; }
    size_t size() const { return rep()->len; }
    const char *data() const { return h.p; }
    const char *c_str() const { h.p[rep()->len] = D_0072BFB4; return h.p; }
    s32 compare(const Str &o) const { return func_00627E60(this, &o); }
};

template <class T> inline const T &min_(const T &a, const T &b)
{
    if (b < a) return b;
    return a;
}

static inline bool less_inl(const Str &a, const Str &b)
{
    size_t sz = a.size();
    size_t osz = b.size();
    size_t len = min_(sz, osz);
    s32 r = memcmp(a.data(), b.data(), len);
    if (!r) r = sz - osz;
    return r < 0;
}

inline bool operator==(const Str &a, const Str &b) { return a.compare(b) == 0; }

extern "C" void func_004C59CC(Str *a, Str *b, s32 c) throw();
extern "C" void func_004C5AFC(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    ~Vec() { func_004C59CC(start, finish, 0); func_004C5AFC(start, eos - start); }
};

extern "C" Vec func_001F28C4(Str s, s32 c) throw();
extern "C" Str func_001EB79C(Str s) throw();
extern "C" Str func_004CD70C(const char *a, const Str &b) throw();

struct Obj;
struct Node {
    s32 color;
    Node *parent;
    Node *left;
    Node *right;
    Str first;
    Obj *second;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct PStr { char *p; PStr(const Str &s) { func_00626FB0((Str *)this, &s); } };
struct Pair {
    PStr first;
    Obj *second;
    Pair(const Str &a, Obj *const &b) : first(a), second(b) {}
    ~Pair();
};

struct Map;
extern "C" {
Iter func_004CD7C8(Map *t, const Str &k) throw();
Iter func_004CD880(Map *t, const Str &k) throw();
void func_004CE178(Iter *it, Node *n) throw();
void func_004CE24C(Iter *it, const Iter *o) throw();
Iter func_004CD900(Map *t, Iter *pos, const Pair &v) throw();
void func_004CE0BC(Pair *p) throw();
}
inline Pair::~Pair() { func_004CE0BC(this); }

static inline Iter map_insert(Map *m, Iter pos, const Pair &v)
{
    Iter p2;
    func_004CE24C(&p2, &pos);
    return func_004CD900(m, &p2, v);
}

struct Map {
    Node *header;
    size_t count;
    s32 comp;
    Iter find(const Str &k) { return func_004CD7C8(this, k); }
    Iter end() { return header; }
    Iter lower_bound(const Str &k) { return func_004CD880(this, k); }
    Obj *&operator[](const Str &k)
    {
        Iter i = lower_bound(k);
        Iter e;
        func_004CE178(&e, header);
        bool ok;
        if ((ok = (i == e || less_inl(k, i.node->first))))
            i = map_insert(this, i, Pair(k, 0));
        return i.node->second;
    }
};

#ifdef VERSION_SCPS_15096
struct Glob {
    s32 counter;
    u8 pad04[0xC];
    s32 p10;
    Obj *font; /* the only font; the older game keeps no map of them */
};

struct Obj {
    u8 pad[0x1C];
    s32 id;
    s32 a;
    s32 b;
    struct NameField {
        char *p;
        NameField &operator=(const Str &o) { func_00627718((Str *)this, o); return *this; }
    } name;
#else
struct Glob {
    s32 counter;
    Map m;
    s32 p10, p14, p18, p1C, p20, p24;
};

struct Obj {
    u8 pad[0x1C];
    s32 x;
    s32 id;
    s32 a;
    s32 b;
    struct NameField {
        char *p;
        NameField &operator=(const Str &o) { func_00627718((Str *)this, o); return *this; }
    } name;
#endif
    Obj();
    static void *operator new(size_t n);
};

extern "C" {
extern Glob *D_0063F96C;
extern char D_006DBF78[];
#ifdef VERSION_SCPS_15096
void func_001EAFEC(Obj *o) throw();
void _ZdlPv(void *p) throw();
#endif
extern char D_006DBF88[];
extern char D_006DBFA0[];
extern char D_006DBFC0[];
extern char D_006DBFD8[];
extern char D_006DBFF0[];
extern char D_006DC008[];
extern char D_006DC028[];
extern char D_006DC040[];
extern char D_006DC058[];
extern char D_006DC070[];
extern char D_006DC088[];
extern char D_006DC0A0[];
extern char D_006DC0B8[];
extern char D_006DC0D0[];
void *func_0041B800(size_t) throw();
void func_001EAEE4(Obj *o) throw();
void func_001EB2E4(Obj *o) throw();
void func_001EAE68(Obj *o) throw();
s32 func_00252E1C(void) throw();
s32 func_00252B3C(s32 mgr, const char *path, s32 pool, s32 z) throw();
void func_00252B8C(s32 mgr, const char *path) throw();
}

inline Obj::Obj() { func_001EAEE4(this); }
inline void *Obj::operator new(size_t n) { return func_0041B800(n); }

#ifdef VERSION_SCPS_15096
/* The older game has one font at a time: the new one replaces the old one. */
extern "C" void func_001EB964(const Str &arg)
{
    Str path(arg);
    Vec parts = func_001F28C4(path, '/');
    Str name(parts.finish[-1]);
    if (D_0063F96C->font) {
        Obj *old = D_0063F96C->font;
        func_001EAFEC(old);
        _ZdlPv(old);
        D_0063F96C->font = 0;
    }
    Obj *obj = D_0063F96C->font = new Obj;
    obj->name = name;
    s32 mgr = func_00252E1C();
    Str full = func_004CD70C("/etc/font/", name);
    s32 res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p10, 0);
    obj->b = res;
    obj->a = res;
    func_001EB2E4(obj);
    obj->id = D_0063F96C->counter++;
    func_001EAE68(obj);
    func_00252B8C(mgr, full.c_str());
}
#else
extern "C" Obj *func_001EB964(const Str &arg)
{
    Str path(arg);
    Vec parts = func_001F28C4(path, '/');
    Str name(parts.finish[-1]);
    Str base = func_001EB79C(name);
    if (D_0063F96C->m.find(arg) != D_0063F96C->m.end())
        return 0;
    Obj *obj = new Obj;
    if (D_0063F96C->m.find(arg) == D_0063F96C->m.end())
        D_0063F96C->m[arg] = obj;
    obj->name = name;
    s32 mgr = func_00252E1C();
    Str full = func_004CD70C(D_006DBF78, name);
    Str full2 = func_004CD70C(D_006DBF78, base);
    s32 res = 0;
    s32 x = 0;
    if (name == Str(D_006DBF88)) {
    } else if (name == Str(D_006DBFA0)) {
        res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p10, 0);
    } else if (name == Str(D_006DBFC0)) {
        res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p14, 0);
    } else if (name == Str(D_006DBFD8) || name == Str(D_006DBFF0) || name == Str(D_006DC008) ||
               name == Str(D_006DC028) || name == Str(D_006DC040) || name == Str(D_006DC058) ||
               name == Str(D_006DC070) || name == Str(D_006DC088)) {
        res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p1C, 0);
        x = func_00252B3C(mgr, full2.c_str(), D_0063F96C->p20, 0);
        func_00252B8C(mgr, full2.c_str());
    } else if (name == Str(D_006DC0A0)) {
        res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p18, 0);
    } else if (name == Str(D_006DC0B8) || name == Str(D_006DC0D0)) {
        res = func_00252B3C(mgr, full.c_str(), D_0063F96C->p24, 0);
    }
    obj->b = res;
    obj->x = x;
    obj->a = res;
    func_001EB2E4(obj);
    obj->id = D_0063F96C->counter++;
    func_001EAE68(obj);
    func_00252B8C(mgr, full.c_str());
    return obj;
}

/* The 2 words after func_001EB964 in retail (0x001EC40C: jr ra; nop) are an empty function that nothing
   references, so the split folded it into func_001EB964. */
extern "C" void func_001EC40C(void)
{
}
#endif
