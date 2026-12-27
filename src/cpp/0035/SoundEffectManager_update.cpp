// Manager update: optionally runs SoundEffectManager_print (flag D_00697D48), updates every item of the second vector
// (SoundResource_update), every handle's object of the first vector (SoundEffect_update), then repeatedly removes the first
// handle whose object is alive (SHandle_isAlive) and finished (SoundEffect_isFinished): erase from the vector, delete the
// object (SoundEffect_destruct + operator delete operator_delete) and kill the handle, until none is left.
// GCC 3.2 libstdc++ vector<T *> shape (see src/cpp/001E/scrollConsoles_update.cpp). The first loop needs it++ (not ++it).
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef unsigned char u8;
typedef int s32;
inline void *operator new(size_t, void *p) throw() { return p; }

struct SHandle {
    void kill();
};
struct Obj;
struct Item;
extern "C" {
Obj *SHandle_h2p(SHandle *h) throw();
int SHandle_isAlive(SHandle *h) throw();
s32 SoundEffectManager_print(void *) throw();
void SoundResource_update(Item *p) throw();
s32 SoundEffect_update(Obj *o) throw();
s32 SoundEffect_isFinished(Obj *o) throw();
void SoundEffect_destruct(Obj *o) throw();
void operator_delete(void *p) throw();
extern u8 D_00697D48;
}

typedef SHandle *E;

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


template <typename _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    typedef __normal_iterator<_Tp *> iterator;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __position)
    {
        if (__position + 1 != end())
            copy(__position + 1, end(), __position);
        --_M_finish;
        _Destroy(_M_finish);
        return __position;
    }
};

struct Mgr {
    vector<SHandle *> handles;
    vector<Item *> items;
};

extern "C" void SoundEffectManager_update(Mgr **self)
{
    if (D_00697D48)
        SoundEffectManager_print(self);

    __normal_iterator<Item **> it;
    for (it = (*self)->items.begin(); it != (*self)->items.end(); it++)
        SoundResource_update(*it);

    iterator it2;
    for (it2 = (*self)->handles.begin(); it2 != (*self)->handles.end(); ++it2)
        SoundEffect_update(SHandle_h2p(*it2));

    bool again;
    do {
        again = false;
        for (it2 = (*self)->handles.begin(); it2 != (*self)->handles.end(); ++it2) {
            SHandle *h = *it2;
            if ((u8)SHandle_isAlive(h) && SoundEffect_isFinished(SHandle_h2p(h))) {
                (*self)->handles.erase(it2);
                Obj *o = SHandle_h2p(h);
                if (o) {
                    SoundEffect_destruct(o);
                    operator_delete(o);
                }
                h->kill();
                again = true;
                break;
            }
        }
    } while (again);
}
