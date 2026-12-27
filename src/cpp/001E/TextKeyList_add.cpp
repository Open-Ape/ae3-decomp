// TextKeyList_add: pushes a copy of a 32-byte value onto the owner's std::deque (GCC 3.2 libstdc++ push_back,
// deque_pushBackAux_Octaword = _M_push_back_aux).
typedef unsigned int size_t;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Elem {
    u128 a, b;
};

inline void *operator new(size_t, void *__p) throw() { return __p; }
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

#ifdef VERSION_SCPS_15096
// std::vector in the Japanese version: std_vector_Octaword_insertAux = _M_insert_aux.
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
};

template <class _Tp>
struct vector;
extern "C" void std_vector_Octaword_insertAux(vector<Elem> *v, __normal_iterator<Elem *> __position, const Elem &__x);

template <class _Tp>
struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x) {
        if (_M_finish != _M_end_of_storage) {
            _Construct(_M_finish, __x);
            ++_M_finish;
        } else
            std_vector_Octaword_insertAux(this, end(), __x);
    }
};
typedef vector<Elem> Container;
#else
template <class _Tp>
struct _Deque_iterator {
    typedef _Tp **_Map_pointer;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;
};

template <class _Tp>
struct deque;
extern "C" void deque_pushBackAux_Octaword(deque<Elem> *d, const Elem &__t);

template <class _Tp>
struct deque {
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    void push_back(const _Tp &__t) {
        if (_M_finish._M_cur != _M_finish._M_last - 1) {
            _Construct(_M_finish._M_cur, __t);
            ++_M_finish._M_cur;
        } else
            deque_pushBackAux_Octaword(this, __t);
    }
};
typedef deque<Elem> Container;
#endif

struct Owner {
    Container *s;
};

extern "C" void TextKeyList_add(Owner *o, Elem e)
{
    o->s->push_back(e);
}
