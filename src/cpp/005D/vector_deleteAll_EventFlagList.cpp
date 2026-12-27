// Reconstructed from retail iterator loop; destructor 005D9470.
// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// vector_destruct_EventFlag = T::~T, operator_delete = operator delete.
struct T { ~T(); };
extern "C" void vector_destruct_EventFlag(T *p);
extern "C" void operator_delete(void *p);
inline T::~T() { vector_destruct_EventFlag(this); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) { p->~T(); operator_delete(p); } }
};
extern "C" void vector_destruct_EventFlag(T *p);


extern "C" DeleteObject vector_deleteAll_EventFlagList(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
