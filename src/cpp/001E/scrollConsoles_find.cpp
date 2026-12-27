// Looks up an active handle (D_0063F8EC->active, a std::vector of handle entries) whose object's name key
// (32 bytes at +0x10) equals Octaword_fromText(name); if none is found, looks up the default name D_006DB678.
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { a = *(const u128 *)((const char *)&o); b = *(const u128 *)((const char *)&o + 16); }
    bool operator==(const Name &o) const { return sameNameAsm2(a, o.a) && sameNameAsm2(b, o.b); }
};
struct SHandle;
struct Obj {
    s32 pad[4];
    Name name;
    Name GetName() { return name; }
};

extern "C" {
extern char D_006DB678[];
Name Octaword_fromText(const char *s) throw();
Obj *SHandle_h2p(SHandle *h) throw();
}

struct E {
    SHandle *h;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    E &operator*() const { return *_M_current; }
    E *operator->() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef __normal_iterator<E *> iterator;

struct vector {
    E *_M_start;
    E *_M_finish;
    E *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Mgr {
    vector active;
};
extern "C" Mgr *D_0063F8EC;

// Loop test: compare the pointer first, then copy it; the copy is what the body dereferences
// (same shape as loadedMusicBanks_contains).
static inline bool more(E *const &p, E *&cur)
{
    bool r = p != D_0063F8EC->active.end().base();
    cur = p;
    return r;
}

extern "C" SHandle *scrollConsoles_find(const char *name)
{
    Name n = Octaword_fromText(name);
    E *cur;
    for (E *p = D_0063F8EC->active._M_start; more(p, cur); ++p) {
        Name m = SHandle_h2p(cur->h)->name;
        if (m == n)
            return p->h;
    }
    return scrollConsoles_find(D_006DB678);
}
