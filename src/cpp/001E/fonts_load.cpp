// fonts_load: creates and registers a resource object for a path (C++, GCC 3.2 libstdc++ COW std::string and
// std::map<std::string, Obj *> at D_0063F96C+4, placeholder names). Splits the path on '/', takes the last part as
// the name and fonts_getMetricsFileName(name) as the base; returns 0 if the path is already in the map, otherwise news a
// 0x30-byte Obj, stores it in map[path], sets its name, loads "<prefix>name" (and for one group of names also
// "<prefix>base") through the archive manager with the pool chosen by comparing the name against fixed strings,
// assigns an id from the global counter and returns the object.
// The unreachable `jr ra; nop` after the last branch in retail is an empty function of its own (fonts_unusedEmpty).
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} } __attribute__((aligned(16)));
struct Rep;
struct Str;
extern "C" {
void string_constructCopy(Str *a, const Str *b) throw();
void string_constructWithCString(Str *s, const char *str, const Alloc &a) throw();
void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
void allocator_destruct_Char(const Alloc *a) throw();
void allocator_destruct_base_Char(void *a) throw();
Str *string_assign(Str *a, const Str &b) throw();
s32 string_compare(const Str *a, const Str *b) throw();
s32 memcmp(const void *a, const void *b, size_t n) throw();
extern char D_0072BFB4;
}

struct Rep { s32 len, cap, ref; void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); allocator_destruct_Char(&a); } };
struct Hider { char *p; ~Hider() { allocator_destruct_base_Char(this); } };
struct Str {
    Hider h;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Str(const Str &o) { string_constructCopy(this, &o); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
    Str &operator=(const Str &o) { string_assign(this, o); return *this; }
    size_t size() const { return rep()->len; }
    const char *data() const { return h.p; }
    const char *c_str() const { h.p[rep()->len] = D_0072BFB4; return h.p; }
    s32 compare(const Str &o) const { return string_compare(this, &o); }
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

extern "C" void vector_destroyPointers_String(Str *a, Str *b, s32 c) throw();
extern "C" void StringVector_free(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
};

extern "C" Vec text_split(Str s, s32 c) throw();
extern "C" Str fonts_getMetricsFileName(Str s) throw();
extern "C" Str string_concat_CString(const char *a, const Str &b) throw();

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

struct PStr { char *p; PStr(const Str &s) { string_constructCopy((Str *)this, &s); } };
struct Pair {
    PStr first;
    Obj *second;
    Pair(const Str &a, Obj *const &b) : first(a), second(b) {}
    ~Pair();
};

struct Map;
extern "C" {
Iter FontMap_find(Map *t, const Str &k) throw();
Iter FontMap_lowerBound(Map *t, const Str &k) throw();
void FontIterator_construct(Iter *it, Node *n) throw();
void FontIterator_copy(Iter *it, const Iter *o) throw();
Iter FontMap_insertNear(Map *t, Iter *pos, const Pair &v) throw();
void FontMapEntry_destruct(Pair *p) throw();
}
inline Pair::~Pair() { FontMapEntry_destruct(this); }

static inline Iter map_insert(Map *m, Iter pos, const Pair &v)
{
    Iter p2;
    FontIterator_copy(&p2, &pos);
    return FontMap_insertNear(m, &p2, v);
}

struct Map {
    Node *header;
    size_t count;
    s32 comp;
    Iter find(const Str &k) { return FontMap_find(this, k); }
    Iter end() { return header; }
    Iter lower_bound(const Str &k) { return FontMap_lowerBound(this, k); }
    Obj *&operator[](const Str &k)
    {
        Iter i = lower_bound(k);
        Iter e;
        FontIterator_construct(&e, header);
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
#else
struct Glob {
    s32 counter;
    Map m;
    s32 p10, p14, p18, p1C, p20, p24;
};
#endif

struct Obj {
    u8 pad[0x1C];
#ifndef VERSION_SCPS_15096
    s32 f1C; /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    s32 id; /* serial number */
    s32 a;
    s32 b;
    struct NameField {
        char *p;
        NameField &operator=(const Str &o) { string_assign((Str *)this, o); return *this; }
    } name;
    Obj();
    static void *operator new(size_t n);
};

extern "C" {
extern Glob *D_0063F96C;
extern char D_006DBF78[];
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
void *operator_new(size_t) throw();
void Font_construct(Obj *o) throw();
#ifdef VERSION_SCPS_15096
void Font_destruct(Obj *o) throw();
void _ZdlPv(void *p) throw();
#endif
void Font_readPages(Obj *o) throw();
void Font_onLoaded(Obj *o) throw();
s32 fileReader(void) throw();
s32 FileReader_load(s32 mgr, const char *path, s32 pool, s32 z) throw();
void FileReader_free(s32 mgr, const char *path) throw();
}

inline Obj::Obj() { Font_construct(this); }
inline void *Obj::operator new(size_t n) { return operator_new(n); }

#ifdef VERSION_SCPS_15096
/* The older game has one font at a time: the new one replaces the old one. */
extern "C" void fonts_load(const Str &arg)
{
    Str path(arg);
    Vec parts = text_split(path, '/');
    Str name(parts.finish[-1]);
    if (D_0063F96C->font) {
        Obj *old = D_0063F96C->font;
        Font_destruct(old);
        _ZdlPv(old);
        D_0063F96C->font = 0;
    }
    Obj *obj = D_0063F96C->font = new Obj;
    obj->name = name;
    s32 mgr = fileReader();
    Str full = string_concat_CString("/etc/font/", name);
    s32 res = FileReader_load(mgr, full.c_str(), D_0063F96C->p10, 0);
    obj->b = res;
    obj->a = res;
    Font_readPages(obj);
    obj->id = D_0063F96C->counter++;
    Font_onLoaded(obj);
    FileReader_free(mgr, full.c_str());
}
#else
/* Loads a font file, and the widths of its letters if there are any, and makes the font known; gives 0 if it was
 * loaded already. */
extern "C" Obj *fonts_load(const Str &arg)
{
    Str path(arg);
    Vec parts = text_split(path, '/');
    Str name(parts.finish[-1]);
    Str base = fonts_getMetricsFileName(name);
    if (D_0063F96C->m.find(arg) != D_0063F96C->m.end())
        return 0;
    Obj *obj = new Obj;
    if (D_0063F96C->m.find(arg) == D_0063F96C->m.end())
        D_0063F96C->m[arg] = obj;
    obj->name = name;
    s32 mgr = fileReader();
    Str full = string_concat_CString(D_006DBF78, name);
    Str full2 = string_concat_CString(D_006DBF78, base);
    s32 res = 0;
    s32 x = 0;
    if (name == Str(D_006DBF88)) {
    } else if (name == Str(D_006DBFA0)) {
        res = FileReader_load(mgr, full.c_str(), D_0063F96C->p10, 0);
    } else if (name == Str(D_006DBFC0)) {
        res = FileReader_load(mgr, full.c_str(), D_0063F96C->p14, 0);
    } else if (name == Str(D_006DBFD8) || name == Str(D_006DBFF0) || name == Str(D_006DC008) ||
               name == Str(D_006DC028) || name == Str(D_006DC040) || name == Str(D_006DC058) ||
               name == Str(D_006DC070) || name == Str(D_006DC088)) {
        res = FileReader_load(mgr, full.c_str(), D_0063F96C->p1C, 0);
        x = FileReader_load(mgr, full2.c_str(), D_0063F96C->p20, 0);
        FileReader_free(mgr, full2.c_str());
    } else if (name == Str(D_006DC0A0)) {
        res = FileReader_load(mgr, full.c_str(), D_0063F96C->p18, 0);
    } else if (name == Str(D_006DC0B8) || name == Str(D_006DC0D0)) {
        res = FileReader_load(mgr, full.c_str(), D_0063F96C->p24, 0);
    }
    obj->b = res;
    obj->f1C = x;
    obj->a = res;
    Font_readPages(obj);
    obj->id = D_0063F96C->counter++;
    Font_onLoaded(obj);
    FileReader_free(mgr, full.c_str());
    return obj;
}

#endif

/* An empty function that nothing refers to. */
extern "C" void fonts_unusedEmpty(void)
{
}
