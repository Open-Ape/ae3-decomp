// delete p, p a std::deque<T> with a non-trivial T (GCC 3.2 libstdc++ shape, placeholder names).
// deque_copyIterator_Octaword = deque iterator copy ctor (out of line), deque_destroyRange_Octaword = __destroy_aux(first, last, __false_type),
// deque_destruct_base_Octaword = ~_Deque_base, _ZdlPv (0x0041A3B0) = operator delete.
struct Elem { int a[8]; }; // the 32-byte record of TextKeyList_sort.cpp; only pointers to it are used here
struct __false_type {};

#ifdef VERSION_SCPS_15096
// std::vector<T> in the Japanese version: std_destroyPointers_Octaword = __destroy_aux(first, last, __false_type),
// vector_destruct_ReviveBoxName = ~_Vector_base.
extern "C" {
void std_destroyPointers_Octaword(Elem *first, Elem *last, __false_type) throw();
void vector_destruct_ReviveBoxName(void *base) throw();
}

inline void _Destroy(Elem *__first, Elem *__last)
{
    std_destroyPointers_Octaword(__first, __last, __false_type());
}

template <class T>
struct _Vector_base {
    T *_M_start; T *_M_finish; T *_M_end_of_storage;
    ~_Vector_base() { vector_destruct_ReviveBoxName(this); }
};
template <class T>
struct vector : _Vector_base<T> {
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
};
typedef vector<Elem> Container;
#else
template <class T> struct _Deque_iterator;
extern "C" {
void deque_copyIterator_Octaword(_Deque_iterator<Elem> *d, const _Deque_iterator<Elem> *s) throw();
void deque_destroyRange_Octaword(_Deque_iterator<Elem> first, _Deque_iterator<Elem> last, __false_type) throw();
void deque_destruct_base_Octaword(void *base) throw();
}

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() {}
    _Deque_iterator(const _Deque_iterator &o) { deque_copyIterator_Octaword(this, &o); }
};

inline void _Destroy(_Deque_iterator<Elem> __first, _Deque_iterator<Elem> __last)
{
    deque_destroyRange_Octaword(__first, __last, __false_type());
}

template <class T>
struct _Deque_base {
    T **_M_map; int _M_map_size; _Deque_iterator<T> _M_start; _Deque_iterator<T> _M_finish;
    ~_Deque_base() { deque_destruct_base_Octaword(this); }
};
template <class T>
struct deque : _Deque_base<T> {
    ~deque() { _Destroy(this->_M_start, this->_M_finish); }
};
typedef deque<Elem> Container;
#endif
struct Owner { Container *d; };

extern "C" void TextKeyList_destruct_base(Owner *o)
{
    delete o->d;
}
