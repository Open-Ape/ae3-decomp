// Reconstructed container operation with placeholder class and field names.
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct String;
extern "C" void func_005113B8(String *a, const String *b) throw();
struct String {
    char *_M_p; char pad[60];
    String(const String &o) { func_005113B8(this, &o); }
};
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
};
typedef __normal_iterator<String *> iterator;
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct vector;
extern "C" void func_0049FEAC(vector *v, iterator __position, const String &__x);
struct vector {
    int pad;
    String *_M_start;
    String *_M_finish;
    String *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
};
extern "C" void func_005113B8(String *a, const String *b) throw();
extern "C" void func_0050FCD8(vector *v, iterator __position, const String &__x);


extern "C" void func_00512610(vector *v, const String &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        _Construct(v->_M_finish, __x);
        ++v->_M_finish;
    } else
        func_0050FCD8(v, v->end(), __x);
}
