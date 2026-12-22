// func_004FE1E8: std::vector<Elem>::_M_insert_aux(iterator, const Elem &) (GCC 3.2 libstdc++ shape, malloc_alloc).
// Elem is 0x80 bytes: a polymorphic base, four vectors and a pose with its own copy constructor. Names are inferred.
#include "common.h"

typedef unsigned int size_t;
typedef int ptrdiff_t;

struct Base;
struct Pose;
struct Elem;
typedef void (*Method)(Elem *);

extern "C" {
void *malloc(size_t) throw();
void free(void *) throw();
void *func_0044E280(size_t) throw();
extern u8 D_006AEB98[], D_006AEC78[];
void func_00240D1C(Pose *, const Pose *) throw();
void func_00240E50(Pose *) throw();
void func_004FE88C(Base *, s32, s32, u8, s32) throw();
Base *func_004FE85C(Base *, const Base *) throw();
}

/* matching device: selects the base code that is called instead of expanded in place. */
struct Called {};

struct Base {
    void **methods;
    void *unk4;
    s32 unk8, unkC;
    u8 unk10, unk11;

    Base(s32 a, s32 b, u8 c, s32 d)
    {
        methods = (void **)D_006AEC78;
        unk4 = (void *)a;
        unk8 = b;
        unkC = d;
        unk10 = c;
        unk11 = c;
    }
    Base(Called) { func_004FE88C(this, 0, unk8, unk10, unkC); }
    Base &operator=(const Base &o)
    {
        unk4 = o.unk4;
        unk8 = o.unk8;
        unkC = o.unkC;
        unk10 = o.unk10;
        unk11 = o.unk11;
        return *this;
    }
    ~Base() { methods = (void **)D_006AEC78; }
};

struct Pose {
    s32 words[5];
    Pose(const Pose &o) { func_00240D1C(this, &o); }
    ~Pose() { func_00240E50(this); }
};

struct Row {
    u128 q;
    Row(const Row &o) { q = o.q; }
};

/* Sets the method table of Elem before its members are built. */
struct Tagged : Base {
    Tagged(s32 a, s32 b, u8 c, s32 d) : Base(a, b, c, d) { methods = (void **)D_006AEB98; }
    Tagged(Called called) : Base(called) { methods = (void **)D_006AEB98; }
};

struct Elem : Tagged {
    Row x, y, z, w;
    Pose pose;

    /* The base is built from the new object's own fields, as in the original. */
    Elem(const Elem &o) : Tagged(0, unk8, unk10, unkC), x(o.x), y(o.y), z(o.z), w(o.w), pose(o.pose)
    {
        unk10 = 0xFF;
        unk11 = 0;
    }
    Elem(Called called, const Elem &o) : Tagged(called), x(o.x), y(o.y), z(o.z), w(o.w), pose(o.pose)
    {
        unk10 = 0xFF;
        unk11 = 0;
    }
    void assign(const Elem &o)
    {
        func_004FE85C(this, &o);
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        pose = o.pose;
    }
    ~Elem() { methods = (void **)D_006AEB98; }
};

inline void *operator new(size_t, void *p) throw() { return p; }

template <typename T>
struct Deref;
template <typename T>
struct Deref<T *> {
    typedef T type;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    typename Deref<_Iterator>::type &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator--() { --_M_current; return *this; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

template <typename T, typename V>
inline void _Construct(T *p, const V &value) { new (p) T(Called(), value); }

/* Table slot 9 is the destructor. */
inline void _Destroy(Elem *p) { ((Method)p->methods[9])(p); }

template <typename I>
inline void _Destroy(I first, I last)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}

template <typename T>
inline T *__copy_backward(T *first, T *last, T *result)
{
    for (ptrdiff_t n = last - first; n > 0; --n)
        (--result)->assign(*--last);
    return result;
}

template <typename T>
inline __normal_iterator<T *> copy_backward(__normal_iterator<T *> first, __normal_iterator<T *> last,
                                            __normal_iterator<T *> result)
{
    return __normal_iterator<T *>(__copy_backward(first.base(), last.base(), result.base()));
}

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = func_0044E280(__n);
        return __result;
    }
    static void deallocate(void *__p, size_t) { free(__p); }
};
template <class _Tp>
struct simple_alloc {
    static _Tp *allocate(size_t __n) { return 0 == __n ? 0 : (_Tp *)malloc_alloc::allocate(__n * sizeof(_Tp)); }
    static void deallocate(_Tp *__p, size_t __n) { if (0 != __n) malloc_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

template <class _Tp>
struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    _Tp *_M_allocate(size_t __n) { return simple_alloc<_Tp>::allocate(__n); }
    void _M_deallocate(_Tp *__p, size_t __n) { simple_alloc<_Tp>::deallocate(__p, __n); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    size_t size() const { return size_t(_M_finish - _M_start); }
};

typedef __normal_iterator<Elem *> iterator;

extern "C" iterator func_004FE70C(iterator, iterator, iterator, s32) throw();

static inline iterator uninitialized_copy(iterator first, iterator last, iterator result)
{
    return func_004FE70C(first, last, result, 0);
}

extern "C" void func_004FE1E8(vector<Elem> *v, iterator __position, const Elem &__x)
{
    if (v->_M_finish != v->_M_end_of_storage) {
        _Construct(v->_M_finish, *(v->_M_finish - 1));
        ++v->_M_finish;
        Elem __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        __new_finish = uninitialized_copy(iterator(v->_M_start), __position, __new_start);
        _Construct(__new_finish.base(), __x);
        ++__new_finish;
        __new_finish = uninitialized_copy(__position, iterator(v->_M_finish), __new_finish);
        /* matching device: the one-pass loop keeps the scheduler from moving the end load over the first store. */
        for (;;) {
            _Destroy(v->begin(), v->end());
            break;
        }
        v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
        v->_M_start = __new_start.base();
        v->_M_finish = __new_finish.base();
        v->_M_end_of_storage = __new_start.base() + __len;
    }
}
