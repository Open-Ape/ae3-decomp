/*
 * std::vector<ChxNode, ChxNodeAlloc<ChxNode> >::_M_insert_aux of the library: called when the memory of the list is full. The
 * form is that of the library of GCC 3.2. matching device: the try block orders two loads as in the original, so this file has
 * exceptions.
 */
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef unsigned long u64 __attribute__((mode(DI)));
extern "C" {
void *MemoryManager_allocate(size_t size, const char *file, const char *func);
int MemoryManager_free(void *p);
extern char D_006EA5D0[];
extern char D_006EA588[];
}
inline void *operator new(size_t, void *p) throw() { return p; }

struct ChxNode {
    u64 d[0x12];
    ~ChxNode() {}
} __attribute__((aligned(16)));

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator--() { --_M_current; return *this; }
    ChxNode &operator*() const { return *_M_current; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }
template <typename _I>
inline bool operator==(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() == b.base(); }
typedef __normal_iterator<ChxNode *> iterator;
struct __false_type {};
inline ChxNode *__copy_backward(ChxNode *__first, ChxNode *__last, ChxNode *__result) {
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
inline iterator copy_backward(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_backward(__first.base(), __last.base(), __result.base()));
}
inline void _Destroy(ChxNode *__p) { __p->~ChxNode(); }
inline void __destroy_aux(iterator __first, iterator __last, __false_type) {
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
inline void _Destroy(iterator __first, iterator __last) { __destroy_aux(__first, __last, __false_type()); }
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }
template <class _Tp>
struct my_alloc {
    static _Tp *allocate(size_t __n) { return (_Tp *)MemoryManager_allocate(__n * sizeof(_Tp), D_006EA5D0, D_006EA588); }
    static void deallocate(_Tp *__p, size_t) { MemoryManager_free(__p); }
};
struct allocator {};
struct vector {
    allocator _M_data_allocator;
    ChxNode *_M_start;
    ChxNode *_M_finish;
    ChxNode *_M_end_of_storage;
    ChxNode *_M_allocate(size_t __n) { return my_alloc<ChxNode>::allocate(__n); }
    void _M_deallocate(ChxNode *__p, size_t __n) { if (__p) my_alloc<ChxNode>::deallocate(__p, __n); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};
extern "C" iterator ChxNodeList_copyRange(iterator first, iterator last, iterator result, __false_type) throw();
extern "C" void ChxNodeList_insert(vector *v, iterator __position, const ChxNode &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        _Construct(v->_M_finish, *(v->_M_finish - 1));
        ++v->_M_finish;
        ChxNode __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        try {
            __new_finish = ChxNodeList_copyRange(iterator(v->_M_start), __position, __new_start, __false_type());
            _Construct(__new_finish.base(), __x);
            ++__new_finish;
            __new_finish = ChxNodeList_copyRange(__position, iterator(v->_M_finish), __new_finish, __false_type());
        } catch (...) {
            _Destroy(__new_start, __new_finish);
            v->_M_deallocate(__new_start.base(), __len);
            throw;
        }
        _Destroy(v->begin(), v->end());
        v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
        v->_M_start = __new_start.base();
        v->_M_finish = __new_finish.base();
        v->_M_end_of_storage = __new_start.base() + __len;
    }
}
