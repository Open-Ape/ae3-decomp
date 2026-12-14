/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 -fno-implicit-inline-templates */
#include "allocator_vector_records.h"

namespace std {
typedef Record00510FE0 R;
typedef AllocatorRecordVector V;
template<> void V::reserve(size_type);
template<> void __destroy_aux(R*, R*, __false_type);
template<> R* __uninitialized_copy_aux(V::const_iterator, V::const_iterator, R*, __false_type);
template<> _Vector_alloc_base<R, RecordAllocator<R>, false>::_Vector_alloc_base(const RecordAllocator<R>&);
}

#include "allocator_vector_group.h"

extern "C" char D_006ECA70[];

template<> inline Group005111E8* RecordAllocator<Group005111E8>::allocate(std::size_t count)
{
    return allocateRecordStorage<Group005111E8>(count, D_006ECA70);
}

namespace std {
typedef AllocatorGroupVector Groups;
template<> V& V::operator=(const V&);
template<> Groups::iterator __uninitialized_copy_aux(Groups::iterator, Groups::iterator, Groups::iterator, __false_type);
template void Groups::_M_insert_aux(iterator, const Group005111E8&);
}
