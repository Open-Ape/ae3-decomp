#include "common.h"

extern "C" void func_004CC26C(void *, void *, s32) throw();
extern "C" void free(void *) throw();

struct Vec_004C9964 {
    void **start;
    void **finish;
    void **end_of_storage;
    ~Vec_004C9964() throw()
    {
        func_004CC26C(start, finish, 0);
        if (end_of_storage - start != 0) {
            free(start);
        }
    }
};

struct Deleter_004C9964 {
    void operator()(Vec_004C9964 *p) { delete p; }
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _I, typename _R>
inline bool operator!=(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() != b.base(); }
typedef __normal_iterator<Vec_004C9964 **, Vec_004C9964 *&> iterator;

extern "C" Deleter_004C9964 func_004C9964(iterator first, iterator last, Deleter_004C9964 fn)
{
    for (; first != last; ++first) {
        fn(*first);
    }
    return fn;
}
