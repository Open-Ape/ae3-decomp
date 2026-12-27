/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 -fno-implicit-inline-templates */
#include "allocator_vector_records.h"

namespace std {
typedef MotStreamKey R;
typedef AllocatorRecordVector V;
template<> void V::reserve(size_type);
template<> void __destroy_aux(R*, R*, __false_type);
template<> R* __uninitialized_copy_aux(V::const_iterator, V::const_iterator, R*, __false_type);
template<> _Vector_alloc_base<R, RecordAllocator<R>, false>::_Vector_alloc_base(const RecordAllocator<R>&);
}

#include "allocator_vector_group.h"

extern "C" char D_006ECA70[];

template<> inline MotStreamNode* RecordAllocator<MotStreamNode>::allocate(std::size_t count)
{
    return allocateRecordStorage<MotStreamNode>(count, D_006ECA70);
}

namespace std {
typedef AllocatorGroupVector Groups;
template<> V& V::operator=(const V&);
template<> Groups::iterator __uninitialized_copy_aux(Groups::iterator, Groups::iterator, Groups::iterator, __false_type);
template void Groups::_M_insert_aux(iterator, const MotStreamNode&);
}
