struct __false_type {};
struct E { int a, b; };
struct VecBase {
    E *_M_start;
    E *_M_finish;
    E *_M_end_of_storage;
    ~VecBase();
};
extern "C" void func_005D9964(VecBase *p) throw();
inline VecBase::~VecBase() { func_005D9964(this); }
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<E *> iterator;
extern "C" void func_00463258(iterator first, iterator last, __false_type) throw();
inline void _Destroy(iterator __first, iterator __last) { func_00463258(__first, __last, __false_type()); }
template <class _Tp>
struct vector : VecBase {
    iterator begin() { return iterator(this->_M_start); }
    iterator end() { return iterator(this->_M_finish); }
    ~vector() { _Destroy(begin(), end()); }
};
typedef vector<E> Vec;
struct T { char pad[0x20]; Vec vec; };
extern "C" void func_0041A3B0(void *p) throw();
typedef unsigned int size_t;
inline void operator delete(void *p) throw() { func_0041A3B0(p); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { delete p; }
};

extern "C" DeleteObject func_005D9780(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
