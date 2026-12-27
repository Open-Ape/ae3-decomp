// Reconstructed from retail iterator loop; destructor 0037F83C.
// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// EntityModel_destruct = T::~T, operator_delete = operator delete.
struct T { ~T(); };
extern "C" void EntityModel_destruct(T *p);
extern "C" void operator_delete(void *p);
inline T::~T() { EntityModel_destruct(this); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) { p->~T(); operator_delete(p); } }
};
extern "C" void EntityModel_destruct(T *p);


extern "C" DeleteObject EntityModels_deleteAll(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
