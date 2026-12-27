typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef unsigned char u8;
inline void *operator new(size_t, void *p) throw() { return p; }

struct SHandle {
    void kill();
};
struct Obj;
extern "C" {
Obj *SHandle_h2p(SHandle *h) throw();
int SHandle_isAlive(SHandle *h) throw();
void ScrollConsole_draw(Obj *o) throw();
void ScrollConsole_destruct(Obj *o) throw();
void operator_delete(void *p) throw();
}

struct E {
    SHandle *h;
};

struct __true_type {};
struct __false_type {};
struct random_access_iterator_tag {};

template <class _Tp> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
};
template <class _It> struct iterator_traits {
    typedef typename _It::value_type value_type;
    typedef typename _It::difference_type difference_type;
    typedef typename _It::iterator_category iterator_category;
};
template <class _Tp> struct iterator_traits<_Tp *> {
    typedef _Tp value_type;
    typedef ptrdiff_t difference_type;
    typedef random_access_iterator_tag iterator_category;
};
template <class _Iter> inline typename iterator_traits<_Iter>::iterator_category __iterator_category(const _Iter &)
{
    return typename iterator_traits<_Iter>::iterator_category();
}
template <class _Iter> inline typename iterator_traits<_Iter>::value_type *__value_type(const _Iter &)
{
    return static_cast<typename iterator_traits<_Iter>::value_type *>(0);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef typename iterator_traits<_Iterator>::iterator_category iterator_category;
    typedef typename iterator_traits<_Iterator>::value_type value_type;
    typedef typename iterator_traits<_Iterator>::difference_type difference_type;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    value_type &operator*() const { return *_M_current; }
    _Iterator operator->() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    __normal_iterator operator+(const difference_type &__n) const { return __normal_iterator(_M_current + __n); }
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline typename __normal_iterator<_I>::difference_type operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return !(a.base() == b.base()); }
template <typename _I>
inline bool operator==(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() == b.base(); }

template <typename _Iterator> struct _Is_normal_iterator { typedef __false_type _Normal; };
template <typename _Iterator> struct _Is_normal_iterator<__normal_iterator<_Iterator> > { typedef __true_type _Normal; };

typedef __normal_iterator<E *> iterator;

template <typename _RandomAccessIter, typename _OutputIter>
inline _OutputIter __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, random_access_iterator_tag)
{
    typedef typename iterator_traits<_RandomAccessIter>::difference_type _Distance;
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_aux2(_InputIter __first, _InputIter __last, _OutputIter __result, __false_type)
{ return __copy(__first, __last, __result, __iterator_category(__first)); }
template <typename _InputIter, typename _OutputIter, typename _Tp>
inline _OutputIter __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, _Tp *)
{
    typedef typename __type_traits<_Tp>::has_trivial_assignment_operator _Trivial;
    return __copy_aux2(__first, __last, __result, _Trivial());
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_ni2(_InputIter __first, _InputIter __last, _OutputIter __result, __true_type)
{ return _OutputIter(__copy_aux(__first, __last, __result.base(), __value_type(__first))); }
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_ni1(_InputIter __first, _InputIter __last, _OutputIter __result, __true_type)
{
    typedef typename _Is_normal_iterator<_OutputIter>::_Normal __Normal;
    return __copy_ni2(__first.base(), __last.base(), __result, __Normal());
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    typedef typename _Is_normal_iterator<_InputIter>::_Normal __Normal;
    return __copy_ni1(__first, __last, __result, __Normal());
}

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }
template <class _Tp> inline void _Destroy(_Tp *__pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, __false_type)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    typedef typename iterator_traits<_ForwardIterator>::value_type _Value_type;
    typedef typename __type_traits<_Value_type>::has_trivial_destructor _Has_trivial_destructor;
    __destroy_aux(__first, __last, _Has_trivial_destructor());
}

struct vector;
extern "C" void vector_insert_ConsoleHandle(vector *v, iterator __position, const E &__x) throw();

struct vector {
    E *_M_start;
    E *_M_finish;
    E *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    void _M_insert_aux(iterator __position, const E &__x) { vector_insert_ConsoleHandle(this, __position, __x); }
    void push_back(const E &__x)
    {
        if (_M_finish != _M_end_of_storage) {
            _Construct(_M_finish, __x);
            ++_M_finish;
        } else
            _M_insert_aux(end(), __x);
    }
    iterator erase(iterator __position)
    {
        if (__position + 1 != end())
            copy(__position + 1, end(), __position);
        --_M_finish;
        _Destroy(_M_finish);
        return __position;
    }
    iterator erase(iterator __first, iterator __last)
    {
        iterator __i(copy(__last, end(), __first));
        _Destroy(__i, end());
        // Same as libstdc++'s "_M_finish = _M_finish - (__last - __first)", but through a reference: retail
        // addresses the killed list's _M_finish as D+0x1C (CSE folds a register address, not this+4).
        E *&__f = _M_finish; __f = __f - (__last - __first);
        return __first;
    }
    void clear() { erase(begin(), end()); }
};

struct Mgr {
    vector active;
    vector pending;
    vector killed;
};
extern "C" Mgr *D_0063F8EC;
// Loop test with an if/return: the label it leaves stops GCC from copying the test in front of the loop, so the
// loop stays rotated with a single test and the body is laid out after the function's return (as in retail).
static inline bool more(E *p, E *e) { if (p == e) return false; return true; }

// Handle manager update: move pending handles into the active list, update every active object, delete and kill
// the objects queued for removal, then drop active handles whose object is gone (SHandle_isAlive false) until none is
// left. SHandle_h2p = handle -> object, ScrollConsole_destruct + operator_delete (operator delete) = delete of that object.
extern "C" void scrollConsoles_update(void)
{
    for (E *p = D_0063F8EC->pending._M_start; more(p, D_0063F8EC->pending._M_finish); ++p)
        D_0063F8EC->active.push_back(*p);
    D_0063F8EC->pending.clear();

    iterator it;
    for (it = D_0063F8EC->active.begin(); it != D_0063F8EC->active.end(); ++it)
        ScrollConsole_draw(SHandle_h2p(it->h));

    for (E *q = D_0063F8EC->killed._M_start; more(q, D_0063F8EC->killed._M_finish); ++q) {
        Obj *o = SHandle_h2p(q->h);
        if (o) {
            ScrollConsole_destruct(o);
            operator_delete(o);
        }
        q->h->kill();
    }
    D_0063F8EC->killed.clear();

    bool again;
    do {
        iterator it2;
        again = false;
        for (it2 = D_0063F8EC->active.begin(); it2 != D_0063F8EC->active.end(); ++it2) {
            if (!(u8)SHandle_isAlive(it2->h)) {
                D_0063F8EC->active.erase(it2);
                again = true;
                break;
            }
        }
    } while (again);
}
