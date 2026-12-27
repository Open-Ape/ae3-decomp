// for_each_delete_ExdbColumn: std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape); T holds a
// COW std::string at +4 whose destructor is inlined. operator_delete = operator delete. Placeholder names.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct Hider;
extern "C" {
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void string_Alloc_hider_destruct(Hider *h);
void operator_delete(void *p);
}

struct Hider {
    char *p;
    ~Hider() { string_Alloc_hider_destruct(this); }
};

struct String {
    Hider h;
    Rep *rep() const { return (Rep *)h.p - 1; }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
    }
};

struct T {
    int f0;
    String name;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    T *&operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<T **> iterator;

struct DeleteObject {
    int dummy;
    void operator()(T *p) const { if (p) { p->~T(); operator_delete(p); } }
};

extern "C" DeleteObject for_each_delete_ExdbColumn(iterator __first, iterator __last, DeleteObject __f)
{
    for (; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
