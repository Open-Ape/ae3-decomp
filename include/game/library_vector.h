#ifndef GAME_LIBRARY_VECTOR_H
#define GAME_LIBRARY_VECTOR_H

/*
 * The vector of the C++ library of the compiler (GCC 3.2, libstdc++), as far as files need it that have copies of its functions.
 * The names with underscores are those of the library.
 *
 * Before the include a file declares malloc, free, memmove and malloc_alloc_oom_malloc (what the library does when there is no memory), and
 * for each type of its vectors two functions, which call the separate copies of the executable:
 *
 *     static inline void insertInto(vector<T> *self, __normal_iterator<T *> position, const T &x);    (insertAux)
 *     static inline void freeStorage(vector<T> *self);                                                 (the destructor)
 */
typedef int ptrdiff_t;

inline void *operator new(size_t, void *place) throw() { return place; }

template <typename Pointer>
struct Target;
template <typename T>
struct Target<T *> {
    typedef T type;
};

template <typename Pointer>
class __normal_iterator {
protected:
    Pointer _M_current;

public:
    __normal_iterator() : _M_current(Pointer()) {}
    explicit __normal_iterator(const Pointer &p) : _M_current(p) {}
    const Pointer &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    typename Target<Pointer>::type &operator*() const { return *_M_current; }
};

template <typename P>
inline bool operator!=(const __normal_iterator<P> &a, const __normal_iterator<P> &b) { return a.base() != b.base(); }
template <typename P>
inline ptrdiff_t operator-(const __normal_iterator<P> &a, const __normal_iterator<P> &b) { return a.base() - b.base(); }

template <typename T>
inline T *__copy(const T *first, const T *last, T *result)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}
template <typename T>
inline T *__copy_backward(const T *first, const T *last, T *result)
{
    const ptrdiff_t count = last - first;
    memmove(result - count, first, sizeof(T) * count);
    return result - count;
}
template <typename T>
inline __normal_iterator<T *> copy(__normal_iterator<T *> first, __normal_iterator<T *> last, __normal_iterator<T *> result)
{
    return __normal_iterator<T *>(__copy(first.base(), last.base(), result.base()));
}
template <typename T>
inline __normal_iterator<T *> copy_backward(__normal_iterator<T *> first, __normal_iterator<T *> last,
                                            __normal_iterator<T *> result)
{
    return __normal_iterator<T *>(__copy_backward(first.base(), last.base(), result.base()));
}

template <class T>
struct vector;
/* The library passes an object without members around, for the memory. */
struct Allocator {
    static void *allocate(size_t bytes)
    {
        void *block = malloc(bytes);
        if (block == 0)
            block = malloc_alloc_oom_malloc(bytes);
        return block;
    }
};

template <class T>
struct vector {
    typedef __normal_iterator<T *> iterator;

    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;

    ~vector() { freeStorage(this); }

    static T *_M_allocate(size_t count) { return count == 0 ? 0 : (T *)Allocator::allocate(count * sizeof(T)); }
    static void _M_deallocate(T *block, const size_t &count)
    {
        if (count != 0)
            free(block);
    }

    T *&finish() { return _M_finish; }
    T *&limit() { return _M_end_of_storage; }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    T &operator[](size_t n) { return *(_M_start + n); }

    void push_back(const T &x)
    {
        if (finish() != limit()) {
            new (finish()) T(x);
            ++finish();
        } else {
            insertInto(this, end(), x);
        }
    }
};

/* _M_insert_aux of the library: makes room in the middle, or takes twice the memory when there is none left. */
template <class T>
inline void insertAux(vector<T> *self, __normal_iterator<T *> position, const T &x)
{
    typedef __normal_iterator<T *> iterator;
    if (self->_M_finish != self->_M_end_of_storage) {
        T *end = self->_M_finish;
        new (end) T(*(end - 1));
        self->_M_finish = end + 1;
        T copyOfX = x;
        copy_backward(position, iterator(self->_M_finish - 2), iterator(self->_M_finish - 1));
        *position.base() = copyOfX;
    } else {
        const size_t oldSize = self->size();
        const size_t newSize = oldSize != 0 ? 2 * oldSize : 1;
        iterator newStart(self->_M_allocate(newSize));
        iterator newFinish(newStart);
        newFinish = copy(iterator(self->_M_start), position, newStart);
        new (newFinish.base()) T(x);
        ++newFinish;
        newFinish = copy(position, iterator(self->_M_finish), newFinish);
        self->_M_deallocate(self->_M_start, self->_M_end_of_storage - self->_M_start);
        self->_M_start = newStart.base();
        self->_M_finish = newFinish.base();
        self->_M_end_of_storage = newStart.base() + newSize;
    }
}

#endif
