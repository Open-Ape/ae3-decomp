// Looks up an element by name in owner->list (a std::vector<Elem *>): builds std::string(name) (unused but
// constructed/destroyed), walks the vector and returns the first element whose name key equals
// Octaword_fromText(name), else 0. GCC 3.2 libstdc++ shape, placeholder names.
// string_constructWithCString = string(const char *, const allocator &), string_Rep_M_dispose = _Rep::_M_dispose,
// allocator_destruct_Char = ~allocator, allocator_destruct_base_Char = ~_Alloc_hider.
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Elem;

extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
Name *SoundResource_getName(Elem *e) throw();
Name Octaword_fromText(const char *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    Elem *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef __normal_iterator<Elem **> Iter;

struct Vec {
    s32 pad[3];
    Elem **_M_start;
    Elem **_M_finish;
    Iter begin() { return Iter(_M_start); }
    Iter end() { return Iter(_M_finish); }
};

struct Owner { Vec *v; };

extern "C" Elem *SoundEffectManager_findResource(Owner *self, const char *name)
{
    String s(name);
    Iter it;
    for (it = self->v->begin(); it != self->v->end(); ++it) {
        if (*SoundResource_getName(*it) == Octaword_fromText(name)) {
            return *it;
        }
    }
    return 0;
}
