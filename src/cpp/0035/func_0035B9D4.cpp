// func_0035B9D4: if the owner holds an entry named `name`, find it in the owner's vector<T*>, delete it and
// erase it (GCC 3.2 libstdc++ vector::erase shape, COW std::string temporary); placeholder names.
// func_0035B79C = Owner::has(name), func_0035AC84 = T::name(), func_0035AEDC = T::~T,
// Octaword_fromText = Name::Name(const char *), func_0041A3B0 = operator delete.
#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; };
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

struct T {
    ~T();
    const Name &name();
};

extern "C" {
void *memmove(void *, const void *, size_t) throw();
Name Octaword_fromText(const char *s) throw();
void func_00627128(String *s, const char *str, Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
s32 func_0035B79C(void *self, const char *name) throw();
const Name *func_0035AC84(T *p) throw();
void func_0035AEDC(T *p) throw();
void func_0041A3B0(void *p) throw();
}
inline T::~T() { func_0035AEDC(this); }
inline const Name &T::name() { return *func_0035AC84(this); }
inline void operator delete(void *p) throw() { func_0041A3B0(p); }

typedef short v8hi __attribute__((vector_size(16)));
static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    T *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }
template <typename _I>
inline bool operator==(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() == b.base(); }

template <typename _Tp>
inline _Tp *__copy(const _Tp *__first, const _Tp *__last, _Tp *__result) {
    memmove(__result, __first, sizeof(_Tp) * (__last - __first));
    return __result + (__last - __first);
}
template <typename _Tp>
inline __normal_iterator<_Tp *> copy(__normal_iterator<_Tp *> __first, __normal_iterator<_Tp *> __last,
                                     __normal_iterator<_Tp *> __result) {
    return __normal_iterator<_Tp *>(__copy(__first.base(), __last.base(), __result.base()));
}

template <class _Tp>
struct vector {
    u8 pad[0xC];
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __position) {
        if (__position + 1 != end())
            copy(__position + 1, end(), __position);
        --_M_finish;
        return __position;
    }
};

struct List : vector<T *> {
};

struct Owner {
    List *list;
};

extern "C" void func_0035B9D4(Owner *self, const char *name)
{
    if (func_0035B79C(self, name)) {
        String s;
        Alloc a;
        func_00627128(&s, name, &a);
        vector<T *>::iterator it;
        for (it = self->list->begin(); it != self->list->end(); ++it) {
            if ((*it)->name() == Octaword_fromText(name)) {
                delete *it;
                self->list->erase(it);
                destroy(&s, &a);
                return;
            }
        }
        destroy(&s, &a);
    }
}
