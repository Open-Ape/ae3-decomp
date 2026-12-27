// SoundEffectManager_removeResource: if the owner holds an entry named `name`, find it in the owner's vector<T*>, delete it and
// erase it (GCC 3.2 libstdc++ vector::erase shape, COW std::string temporary); placeholder names.
// SoundEffectManager_findResource = Owner::has(name), SoundResource_getName = T::name(), SoundResource_destruct = T::~T,
// Octaword_fromText = Name::Name(const char *), operator_delete = operator delete.
#include "common.h"
#include "name_compare.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;

struct Name { u128 a, b; };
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
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
s32 SoundEffectManager_findResource(void *self, const char *name) throw();
const Name *SoundResource_getName(T *p) throw();
void SoundResource_destruct(T *p) throw();
void operator_delete(void *p) throw();
}
inline T::~T() { SoundResource_destruct(this); }
inline const Name &T::name() { return *SoundResource_getName(this); }
inline void operator delete(void *p) throw() { operator_delete(p); }

static inline bool operator==(const Name &x, const Name &y)
{
    return sameName(x.a, y.a) && sameName(x.b, y.b);
}

static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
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

extern "C" void SoundEffectManager_removeResource(Owner *self, const char *name)
{
    if (SoundEffectManager_findResource(self, name)) {
        String s;
        Alloc a;
        string_constructWithCString(&s, name, &a);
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
