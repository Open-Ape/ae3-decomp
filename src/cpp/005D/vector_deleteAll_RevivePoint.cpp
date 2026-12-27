struct __false_type {};
struct E { int a, b; };
struct VecBase {
    E *_M_start;
    E *_M_finish;
    E *_M_end_of_storage;
    ~VecBase();
};
extern "C" void vector_destruct_ReviveBoxName(VecBase *p) throw();
inline VecBase::~VecBase() { vector_destruct_ReviveBoxName(this); }
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<E *> iterator;
extern "C" void std_destroyPointers_Octaword(iterator first, iterator last, __false_type) throw();
inline void _Destroy(iterator __first, iterator __last) { std_destroyPointers_Octaword(__first, __last, __false_type()); }
template <class _Tp>
struct vector : VecBase {
    iterator begin() { return iterator(this->_M_start); }
    iterator end() { return iterator(this->_M_finish); }
    ~vector() { _Destroy(begin(), end()); }
};
typedef vector<E> Vec;
struct T { char pad[0x20]; Vec vec; };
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

/* Deletes all start places of the player that belong to a ReviveEx object, with their lists of boxes. */
extern "C" DeleteObject vector_deleteAll_RevivePoint(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
