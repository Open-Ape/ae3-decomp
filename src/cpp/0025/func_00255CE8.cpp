// delete of the manager object at D_00649680: for_each over its std::vector<T*> (null-checked virtual call),
// lock sync, vector cleared, member destructors (vector base, lock), operator delete. Placeholder names.
#include "common.h"

struct Obj;
struct Fn {
    int dummy;
};

extern "C" {
void *memmove(void *dst, const void *src, unsigned int n) throw();
Fn func_0050C4E4(Obj **first, Obj **last, Fn f) throw();
void func_0050C6A8(void *v) throw();
s32 func_0036D7FC(void *lock) throw();
void func_0036D5A8(void *lock) throw();
}

template <class T>
inline T *__copy_trivial(const T *first, const T *last, T *result)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

struct Lock {
    u8 pad[4];
    void sync() { func_0036D7FC(this); }
    ~Lock() { func_0036D5A8(this); }
};

struct VecBase {
    Obj **_M_start;
    Obj **_M_finish;
    Obj **_M_end_of_storage;
    ~VecBase() { func_0050C6A8(this); }
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline int operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

typedef __normal_iterator<Obj **> iterator;

template <class T>
inline iterator copy(iterator first, iterator last, iterator result)
{
    return iterator(__copy_trivial<Obj *>(first.base(), last.base(), result.base()));
}

struct Vec : VecBase {
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Mgr {
    s32 unk0;
    Lock lock;
    Vec list;
    ~Mgr()
    {
        func_0050C4E4(list.begin().base(), list.end().base(), Fn());
        lock.sync();
        /* list.erase(list.begin(), list.end()), written out */
        iterator first = list.begin();
        iterator last = list.end();
        copy<Obj *>(last, list.end(), first);
        list._M_finish = list._M_finish - (last - first);
    }
};

extern "C" Mgr *D_00649680;

extern "C" void func_00255CE8(void)
{
    delete D_00649680;
    D_00649680 = 0;
}
