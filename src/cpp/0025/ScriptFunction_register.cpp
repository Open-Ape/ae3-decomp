// ScriptFunction_register: register x with the global manager: if x's key (x + 0x10) is not yet in the map at +4,
// push x onto the vector<T *> at +8 (GCC 3.2 libstdc++ push_back, func_0050C54C = _M_insert_aux) and insert
// (key, x) into the map. The vector fields are read through reference accessors so the inlined push_back
// addresses them off the manager pointer (s0 + 12 / s0 + 16) like retail.
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef void *_Tp;
typedef __normal_iterator<_Tp *> iterator;

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct vector;
extern "C" void func_0050C54C(vector *v, iterator __position, const _Tp &__x);

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    _Tp *&fin() { return _M_finish; }
    _Tp *&eos() { return _M_end_of_storage; }
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x) {
        if (fin() != eos()) {
            _Construct(fin(), __x);
            ++fin();
        } else
            func_0050C54C(this, end(), __x);
    }
};

struct Mgr {
    int m0;
    int m4; /* map */
    vector vec;
};

extern "C" {
extern Mgr *D_00649680;
int func_0036D6F4(void *map, void *key);
int func_0036D610(void *map, void *key, void *val);

void ScriptFunction_register(void *x) {
    Mgr *g = D_00649680;
    if (func_0036D6F4(&g->m4, (char *)x + 0x10) == 0) {
        g->vec.push_back(x);
        func_0036D610(&g->m4, (char *)x + 0x10, x);
    }
}
}
