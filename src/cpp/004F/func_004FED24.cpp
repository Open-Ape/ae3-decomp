typedef unsigned int size_t;

extern "C" {
void func_004FEDA8(void **p, size_t n) throw();
void func_0041A3B0(void *p) throw();
void func_00245D0C(void *p) throw();
}

struct Item {
    ~Item() { func_00245D0C(this); }
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator &operator++() { ++_M_current; return *this; }
    void *&operator*() const { return *_M_current; }
    const _Iterator &base() const { return _M_current; }
};

typedef __normal_iterator<void **> iterator;
inline bool operator!=(const iterator &a, const iterator &b) { return a.base() != b.base(); }

struct VB {
    void **_M_start;
    void **_M_finish;
    void **_M_end_of_storage;
    void _M_deallocate(void **__p, size_t __n) { func_004FEDA8(__p, __n); }
    ~VB() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};
struct V : VB {
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    ~V() {}
};

struct O {
    int unk0;
    V v;
};

extern "C" void func_004FED24(O *o) {
    for (iterator it = o->v.begin(); it != o->v.end(); ++it) {
        delete (Item *)*it;
    }
    o->v.~V();
}
