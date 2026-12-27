typedef unsigned int size_t;

extern "C" {
void vector_free_CollisionPart(void **p, size_t n) throw();
void operator_delete(void *p) throw();
void CollisionPart_destruct(void *p) throw();
}

struct Item {
    ~Item() { CollisionPart_destruct(this); }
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
    void _M_deallocate(void **__p, size_t __n) { vector_free_CollisionPart(__p, __n); }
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

/* Deletes all collision meshes of a model and the list of them. */
extern "C" void ModelCollisionImpl_destruct(O *o) {
    for (iterator it = o->v.begin(); it != o->v.end(); ++it) {
        delete (Item *)*it;
    }
    o->v.~V();
}
