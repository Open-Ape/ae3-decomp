// SpuLocalMemory_reserveDspAreas: on first call registers two fixed memory regions in the global region vector D_006981B8 (the
// table SpuLocalMemory_print prints): new Entry, name = C string (GCC 3.2 COW std::string), offset 0x1D9000 / 0x1F9000,
// size 0x7000, then push_back; afterwards always calls SpuLocalMemory_sortRegions(self). In retail the first entry has its
// std::string assign, allocator destructor and push_back inlined while the second calls the out-of-line copies
// (string_assignCharsN, allocator_destruct_Char, vector_pushBack_SpuRegion), as when the -Os inliner's budget runs out; the two constructors
// and the explicit calls model that.
#include "common.h"

inline void *operator new(unsigned int, void *p) { return p; }

typedef unsigned int size_t;

extern "C" {
size_t strlen(const char *s);
void *memcpy(void *d, const void *s, size_t n);
void *memmove(void *d, const void *s, size_t n);
extern const size_t D_0072BFB0;
extern const char D_0072BFB4;
extern char D_00714F80[];
extern char D_00714F98[];
extern char D_00714FB0[];
extern u8 D_006981C4;
void std_throw_length_error(const char *msg);
void *operator_new(size_t);
}

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };

struct Rep {
    size_t len, cap;
    s32 ref;
    bool is_shared() const { return ref > 0; }
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
    Hider(char *d) : p(d) {}
};

struct Str;
extern "C" Str &string_M_replace_safe_constCharRange(Str *self, char *i1, char *i2, const char *k1, const char *k2);
extern "C" Str *string_assignCharsN(Str *a, const char *s, size_t n);

struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str(int) : h(D_00772900.refcopy()) {}
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    size_t size() const { return rep()->len; }
    char *data() const { return h.p; }
    Str &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    Str &assign(const char *s, size_t n)
    {
        if (n > D_0072BFB0)
            std_throw_length_error(D_00714F98);
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return string_M_replace_safe_constCharRange(this, data(), data() + size(), s, s + n);
        size_t pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
};

struct Entry {
    Str name;
    s32 offset;
    s32 size;
    Entry() {}
    Entry(int) : name(0) {}
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef Entry *_Tp;
typedef __normal_iterator<_Tp *> iterator;
inline void *operator new(size_t, _Tp *p) throw() { return p; }

struct Vec;
extern "C" void vector_insert_SpuRegion(Vec *v, iterator __position, const _Tp &__x);
extern "C" void vector_pushBack_SpuRegion(Vec *v, const _Tp &__x);

struct Vec {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) _Tp(__x);
            ++_M_finish;
        } else
            vector_insert_SpuRegion(this, end(), __x);
    }
};
extern "C" Vec D_006981B8;

struct Pool;
extern "C" void SpuLocalMemory_sortRegions(Pool *self);

/* The Japanese version has no flag and registers the regions on every call. */
#ifdef VERSION_SCPS_15096
#define FIRST_CALL true
#else
#define FIRST_CALL (!D_006981C4)
#endif

extern "C" void SpuLocalMemory_reserveDspAreas(Pool *self)
{
    if (FIRST_CALL) {
        Entry *e;
        Entry *e2;
#ifndef VERSION_SCPS_15096
        D_006981C4 = 1;
#endif
        e = new (operator_new(sizeof(Entry))) Entry(0);
        e->name.assign(D_00714F80);
        e->size = 0x7000;
        e->offset = 0x1D9000;
        D_006981B8.push_back(e);
        e2 = new (operator_new(sizeof(Entry))) Entry;
        e2->name = D_00714FB0;
        e2->offset = 0x1F9000;
        e2->size = 0x7000;
        vector_pushBack_SpuRegion(&D_006981B8, e2);
    }
    SpuLocalMemory_sortRegions(self);
}
