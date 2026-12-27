struct Fn {};
struct E { int a, b; };
struct VecBase {
    E *_M_start;
    E *_M_finish;
    E *_M_end_of_storage;
    ~VecBase();
};
extern "C" void vector_destruct_ReviveEntityBox(VecBase *p) throw();
inline VecBase::~VecBase() { vector_destruct_ReviveEntityBox(this); }
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<E *> iterator;
extern "C" Fn vector_deleteEach_ReviveEntityBox(iterator first, iterator last, Fn) throw();
inline void _Destroy(iterator __first, iterator __last) { vector_deleteEach_ReviveEntityBox(__first, __last, Fn()); }
template <class _Tp>
struct vector : VecBase {
    iterator begin() { return iterator(this->_M_start); }
    iterator end() { return iterator(this->_M_finish); }
    ~vector() { _Destroy(begin(), end()); }
};
typedef vector<E> Vec;
struct T { char pad[0xA0]; Vec vec; };
extern "C" void operator_delete(void *p) throw();
typedef unsigned int size_t;
inline void operator delete(void *p) throw() { operator_delete(p); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { delete p; }
};

/* Deletes all return places of a Revive object together with their touch boxes. */
extern "C" DeleteObject vector_deleteEach_ReviveEntityPoint(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
