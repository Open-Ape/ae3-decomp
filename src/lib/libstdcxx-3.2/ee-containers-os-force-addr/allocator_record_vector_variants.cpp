/* matching device: -fno-exceptions -fforce-addr */
#include "allocator_vector_records.h"

typedef RecordLanes00510FE0 QuadwordLanes;

struct Record0051051C {
    float first, second;
    QuadwordLanes a, b, c;
    Record0051051C(const Record0051051C& src)
        : first(src.first), second(src.second), a(src.a), b(src.b), c(src.c) {}
};


extern "C" char D_006ECAB8[];

template<> inline Record0051051C* RecordAllocator<Record0051051C>::allocate(std::size_t count)
{
    return allocateRecordStorage<Record0051051C>(count, D_006ECAB8);
}

namespace std {
typedef vector<Record0051051C, RecordAllocator<Record0051051C> > Vector0051051C;
template void Vector0051051C::_M_insert_aux(iterator, const Record0051051C&);
/* defined in another source */
extern template Vector0051051C::iterator __uninitialized_copy_aux(
    Vector0051051C::iterator, Vector0051051C::iterator, Vector0051051C::iterator, __false_type);

}
