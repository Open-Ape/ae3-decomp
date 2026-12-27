// LetterSpriteLists_destruct: destructor of a class whose first part is (int, std::vector<Elem *>): deletes every non-null element
// (inline ~Elem: LetterSpriteList_clear(this), LetterSpriteList_freeNode(f0, 1); operator delete = operator_delete), then the vector's
// _M_deallocate (LetterSpriteLists_free). Named via config/cpp_symbols.txt (D1 and D2 share retail's one copy).
typedef unsigned int size_t;
struct Elem;
extern "C" {
void operator_delete(void *p) throw();
void LetterSpriteList_clear(Elem *p) throw();
void LetterSpriteLists_free(Elem **p, size_t n) throw();
void LetterSpriteList_freeNode(void *p, size_t n) throw();
}
#ifdef VERSION_SCPS_15096
// The Japanese elements are vectors instead of lists: the inline ~Elem only releases the storage.
struct Elem {
    void **_M_start;
    void **_M_finish;
    void **_M_end_of_storage;
    void destroy() { LetterSpriteList_freeNode(_M_start, _M_end_of_storage - _M_start); }
};
#else
struct Elem {
    void *f0;
    void destroy()
    {
        LetterSpriteList_clear(this);
        LetterSpriteList_freeNode(f0, 1);
    }
};
#endif
template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
template <typename _IL, typename _IR, typename _RL, typename _RR>
inline int operator-(const __normal_iterator<_IL, _RL> &a, const __normal_iterator<_IR, _RR> &b) { return a.base() - b.base(); }
typedef __normal_iterator<Elem **, Elem *&> iterator;
typedef __normal_iterator<Elem *const *, Elem *const &> const_iterator;

struct Vec {
    int f0;
    Elem **_M_start;
    Elem **_M_finish;
    Elem **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator end() const { return const_iterator(_M_finish); }
    size_t size() const { return size_t(end() - begin()); }
    Elem *&operator[](size_t n) { return *(begin() + n); }
    ~Vec() { LetterSpriteLists_free(_M_start, _M_end_of_storage - _M_start); }
};
struct M_004CDF24 : Vec {
    ~M_004CDF24();
};

M_004CDF24::~M_004CDF24()
{
    for (size_t i = 0; i < size(); ++i) {
        Elem *p = (*this)[i];
        if (p) {
            p->destroy();
            operator_delete(p);
        }
    }
}
