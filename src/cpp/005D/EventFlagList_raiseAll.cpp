typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" void *memmove(void *, const void *, size_t);

struct Obj {
    bool flag;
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
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    Obj *&operator*() const { return *_M_current; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Obj **> iterator;

inline Obj **__copy_trivial(Obj *const *__first, Obj *const *__last, Obj **__result) {
    memmove(__result, __first, sizeof(Obj *) * (__last - __first));
    return __result + (__last - __first);
}
inline iterator copy(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_trivial(__first.base(), __last.base(), __result.base()));
}

struct vector {
    Obj **_M_start;
    Obj **_M_finish;
    Obj **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __first, iterator __last) {
        iterator __i(copy(__last, end(), __first));
        _M_finish = _M_finish - (__last - __first);
        return __first;
    }
    void clear() { erase(begin(), end()); }
};

struct Owner {
    vector list;
};

/* Sets all flags that wait for an event, empties their list and gives back how many they were. */
extern "C" int EventFlagList_raiseAll(Owner *o) {
    int count = 0;
    for (iterator it = o->list.begin(); it != o->list.end(); ++it) {
        (*it)->flag = true;
        ++count;
    }
    iterator first = o->list.begin();
    iterator last = o->list.end();
    copy(last, last, first);
    o->list._M_finish = o->list._M_finish - (last - first);
    return count;
}
