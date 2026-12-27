// std::vector<std::string>::operator=(const vector &) (GCC 3.2 libstdc++ shape).
// string_assign = string::operator=, string_destruct = ~string (out of line),
// vector_uninitializedCopy_String = __uninitialized_copy_aux(first, last, result, __false_type), vector_copyConst_String = out-of-line copy
// (first, last, result, tag), malloc_alloc_allocate = allocator allocate, free = deallocate. The first _Destroy reads
// _M_finish into a local first: retail loads _M_finish before _M_start there.
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void free(void *);
void *malloc_alloc_allocate(size_t) throw();
}

struct String;
extern "C" String *string_assign(String *a, const String *b) throw();
extern "C" void string_destruct(String *s) throw();

struct String {
    char *_M_p;
    String &operator=(const String &o) { return *string_assign(this, &o); }
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<String *> iterator;
typedef __normal_iterator<const String *> const_iterator;
struct __false_type {};
struct random_access_iterator_tag {};
extern "C" String *vector_uninitializedCopy_String(const String *first, const String *last, String *result, __false_type) throw();
extern "C" String *vector_copyConst_String(const String *first, const String *last, String *result,
                                 random_access_iterator_tag) throw();

inline String *__copy(const String *__first, const String *__last, String *__result) {
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
inline void _Destroy(String *__p) { string_destruct(__p); }
inline void _Destroy(String *__first, String *__last) {
    for (; __first != __last; ++__first)
        _Destroy(__first);
}
inline void _Destroy(iterator __first, iterator __last) {
    for (; __first != __last; ++__first)
        _Destroy(__first.base());
}

struct vector {
    String *_M_start;
    String *_M_finish;
    String *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator begin() const { return const_iterator(_M_start); }
    const_iterator end() const { return const_iterator(_M_finish); }
    size_t size() const { return size_t(end() - begin()); }
    size_t capacity() const { return size_t(_M_end_of_storage - _M_start); }
    String *_M_allocate(size_t __n) { return __n != 0 ? (String *)malloc_alloc_allocate(__n * sizeof(String)) : 0; }
    void _M_deallocate(String *__p, size_t __n) { if (__n != 0) free(__p); }
    String *_M_allocate_and_copy(size_t __n, const_iterator __first, const_iterator __last) {
        String *__result = _M_allocate(__n);
        vector_uninitializedCopy_String(__first.base(), __last.base(), __result, __false_type());
        return __result;
    }
};

extern "C" vector *vector_assign_String(vector *v, const vector *__x) {
    if (__x != v) {
        const size_t __xlen = __x->size();
        if (__xlen > v->capacity()) {
            String *__tmp = v->_M_allocate_and_copy(__xlen, __x->begin(), __x->end());
            { String *__l = v->_M_finish; _Destroy(v->_M_start, __l); }
            v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
            v->_M_start = __tmp;
            v->_M_end_of_storage = v->_M_start + __xlen;
        } else if (v->size() >= __xlen) {
            iterator __i(__copy(__x->begin().base(), __x->end().base(), v->begin().base()));
            _Destroy(__i, v->end());
        } else {
            vector_copyConst_String(__x->begin().base(), (__x->begin() + v->size()).base(), v->_M_start,
                          random_access_iterator_tag());
            vector_uninitializedCopy_String((__x->begin() + v->size()).base(), __x->end().base(), v->_M_finish, __false_type());
        }
        v->_M_finish = v->_M_start + __xlen;
    }
    return v;
}
