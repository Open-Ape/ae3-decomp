/*
 * std::vector<MeshPrim>::_M_insert_aux of the library, for the list drawnMeshes: MeshPrim::draw calls it when the memory of
 * the list is full. It makes twice as much room, copies all, and frees the old memory.
 * NotedMesh is MeshPrim (collision_detector.h), written so that the parts are called or built in as in the original.
 */
#include "common.h"

typedef unsigned int size_t;
typedef int ptrdiff_t;

struct Prim;
struct Body;
struct NotedMesh;
typedef void (*Method)(NotedMesh *);

extern "C" {
void *malloc(size_t) throw();
void free(void *) throw();
void *malloc_alloc_oom_malloc(size_t) throw();
extern u8 MeshPrim_vtable[], CollisionPrim_vtable[];
void CollisionBody_constructCopy(Body *, const Body *) throw();
void CollisionBody_destruct(Body *) throw();
void CollisionPrim_construct(Prim *, s32, s32, u8, s32) throw();
Prim *CollisionPrim_assign(Prim *, const Prim *) throw();
}

/* matching device: selects the code of the base class that is called instead of expanded in place. */
struct Called {};

struct Prim {
    void **vtable;
    void *object;
    s32 shape, attribute;
    u8 include, exclude;

    Prim(s32 a, s32 b, u8 c, s32 d)
    {
        vtable = (void **)CollisionPrim_vtable;
        object = (void *)a;
        shape = b;
        attribute = d;
        include = c;
        exclude = c;
    }
    Prim(Called) { CollisionPrim_construct(this, 0, shape, include, attribute); }
    Prim &operator=(const Prim &o)
    {
        object = o.object;
        shape = o.shape;
        attribute = o.attribute;
        include = o.include;
        exclude = o.exclude;
        return *this;
    }
    ~Prim() { vtable = (void **)CollisionPrim_vtable; }
};

/* CollisionBody: its constructor and destructor are called. */
struct Body {
    s32 fields[5];
    Body(const Body &o) { CollisionBody_constructCopy(this, &o); }
    ~Body() { CollisionBody_destruct(this); }
};

struct Row {
    u128 q;
    Row(const Row &o) { q = o.q; }
};

/* Sets the table of virtual functions of MeshPrim before its members are built. */
struct Tagged : Prim {
    Tagged(s32 a, s32 b, u8 c, s32 d) : Prim(a, b, c, d) { vtable = (void **)MeshPrim_vtable; }
    Tagged(Called called) : Prim(called) { vtable = (void **)MeshPrim_vtable; }
};

struct NotedMesh : Tagged {
    Row x, y, z, w;
    Body pose;

    /* The base is built from the new object's own fields, as in the original. */
    NotedMesh(const NotedMesh &o) : Tagged(0, shape, include, attribute), x(o.x), y(o.y), z(o.z), w(o.w), pose(o.pose)
    {
        include = 0xFF;
        exclude = 0;
    }
    NotedMesh(Called called, const NotedMesh &o) : Tagged(called), x(o.x), y(o.y), z(o.z), w(o.w), pose(o.pose)
    {
        include = 0xFF;
        exclude = 0;
    }
    void assign(const NotedMesh &o)
    {
        CollisionPrim_assign(this, &o);
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        pose = o.pose;
    }
    ~NotedMesh() { vtable = (void **)MeshPrim_vtable; }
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
inline void _Destroy(NotedMesh *p) { ((Method)p->vtable[9])(p); }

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
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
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

typedef __normal_iterator<NotedMesh *> iterator;

extern "C" iterator MeshPrimList_copyTo(iterator, iterator, iterator, s32) throw();

static inline iterator uninitialized_copy(iterator first, iterator last, iterator result)
{
    return MeshPrimList_copyTo(first, last, result, 0);
}

extern "C" void MeshPrimList_insert(vector<NotedMesh> *v, iterator __position, const NotedMesh &__x)
{
    if (v->_M_finish != v->_M_end_of_storage) {
        _Construct(v->_M_finish, *(v->_M_finish - 1));
        ++v->_M_finish;
        NotedMesh __x_copy = __x;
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
