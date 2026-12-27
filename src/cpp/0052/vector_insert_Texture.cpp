/* The vector of the hidden textures (src/game/screen/texture_db.cpp) puts an entry at a place and grows if it has to: _M_insert_aux of
 * std::vector<TextureEntry *>, written like the library. */
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void vector_free_Texture(void *, size_t);
void *memmove(void *, const void *, size_t);
void *malloc_alloc_oom_malloc(size_t);
int vector_copyBackward_Texture(void *const *, void *const *, void **);
}
inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

template <typename T>
inline T *__copy(const T *__first, const T *__last, T *__result) {
    memmove(__result, __first, sizeof(T) * (__last - __first));
    return __result + (__last - __first);
}
template <typename T>
inline __normal_iterator<T *> uninitialized_copy(__normal_iterator<T *> __first, __normal_iterator<T *> __last,
                                                 __normal_iterator<T *> __result) {
    return __normal_iterator<T *>(__copy(__first.base(), __last.base(), __result.base()));
}
template <typename T>
inline __normal_iterator<T *> copy_backward(__normal_iterator<T *> __first, __normal_iterator<T *> __last,
                                            __normal_iterator<T *> __result) {
    return __normal_iterator<T *>((T *)vector_copyBackward_Texture(__first.base(), __last.base(), __result.base()));
}

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
};
template <class _Tp>
struct simple_alloc {
    static _Tp *allocate(size_t __n) { return 0 == __n ? 0 : (_Tp *)malloc_alloc::allocate(__n * sizeof(_Tp)); }
};

template <class _Tp>
struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    _Tp *_M_allocate(size_t __n) { return simple_alloc<_Tp>::allocate(__n); }
    void _M_deallocate(_Tp *__p, size_t __n) { vector_free_Texture(__p, __n); }
    size_t size() const { return size_t(_M_finish - _M_start); }
};

typedef void *_Tp;
typedef __normal_iterator<_Tp *> iterator;
extern "C" void vector_insert_Texture(vector<_Tp> *v, iterator __position, const _Tp &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        new (v->_M_finish) _Tp(*(v->_M_finish - 1));
        ++v->_M_finish;
        _Tp __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        __new_finish = uninitialized_copy(iterator(v->_M_start), __position, __new_start);
        new (__new_finish.base()) _Tp(__x);
        ++__new_finish;
        __new_finish = uninitialized_copy(__position, iterator(v->_M_finish), __new_finish);
        v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
        v->_M_start = __new_start.base();
        v->_M_finish = __new_finish.base();
        v->_M_end_of_storage = __new_start.base() + __len;
    }
}
