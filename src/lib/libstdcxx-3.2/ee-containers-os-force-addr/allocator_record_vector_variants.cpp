/* matching device: -fno-exceptions -fforce-addr */
#include "allocator_vector_records.h"

typedef RecordLanes00510FE0 QuadwordLanes;

struct MotStreamCamKey {
    float first, second;
    QuadwordLanes a, b, c;
    MotStreamCamKey(const MotStreamCamKey& src)
        : first(src.first), second(src.second), a(src.a), b(src.b), c(src.c) {}
};


extern "C" char D_006ECAB8[];

template<> inline MotStreamCamKey* RecordAllocator<MotStreamCamKey>::allocate(std::size_t count)
{
    return allocateRecordStorage<MotStreamCamKey>(count, D_006ECAB8);
}

namespace std {
typedef vector<MotStreamCamKey, RecordAllocator<MotStreamCamKey> > Vector0051051C;
template void Vector0051051C::_M_insert_aux(iterator, const MotStreamCamKey&);
/* defined in another source */
extern template Vector0051051C::iterator __uninitialized_copy_aux(
    Vector0051051C::iterator, Vector0051051C::iterator, Vector0051051C::iterator, __false_type);

}
