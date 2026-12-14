/* matching device: -fno-exceptions -fforce-addr */
#include "allocator_vector_records.h"

template<class T>
inline T* RecordAllocator<T>::allocate(std::size_t count)
{
    return allocateRecordStorage<T>(count, D_006EC5B0);
}

/* defined in another source */
extern template Record00510FE0* RecordAllocator<Record00510FE0>::allocate(std::size_t);

namespace std {
typedef Record00510FE0 R;
typedef AllocatorRecordVector V;
template void V::_M_insert_aux(iterator, const R&);
template V::iterator __uninitialized_copy_aux(V::iterator, V::iterator, V::iterator, __false_type);
}
