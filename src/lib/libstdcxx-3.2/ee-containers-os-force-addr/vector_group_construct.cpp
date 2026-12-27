/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_groups.h"

namespace std {
typedef allocator<Record004ED480> RecordAllocator;
typedef allocator<RecordGroup004ED504> GroupAllocator;
typedef _Vector_alloc_base<Record004ED480, RecordAllocator, true> RecordStorage;
typedef _Vector_alloc_base<RecordGroup004ED504, GroupAllocator, true> GroupStorage;

template<> RecordAllocator::~allocator() throw();
template<> GroupAllocator::~allocator() throw();
template<> RecordStorage::_Vector_alloc_base(const RecordAllocator&);
template<> GroupStorage::_Vector_alloc_base(const GroupAllocator&);
template<> Record004ED480* __uninitialized_copy_aux(
    vector<Record004ED480>::const_iterator, vector<Record004ED480>::const_iterator, Record004ED480*, __false_type);
template<> RecordGroup004ED504* __uninitialized_copy_aux(
    vector<RecordGroup004ED504>::const_iterator, vector<RecordGroup004ED504>::const_iterator,
    RecordGroup004ED504*, __false_type);

extern void* allocateNestedBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");

template<> inline Record004ED480* RecordStorage::_M_allocate(size_t count)
{
    return count ? static_cast<Record004ED480*>(allocateNestedBytes(count * sizeof(Record004ED480))) : 0;
}

template<> inline RecordGroup004ED504* GroupStorage::_M_allocate(size_t count)
{
    return count ? static_cast<RecordGroup004ED504*>(allocateNestedBytes(count * sizeof(RecordGroup004ED504))) : 0;
}
}

// Both callers have checked the destination before entering the complete-object copy constructor.
template<class T> inline void* operator new(std::size_t, T& destination)
{
    return &destination;
}

extern "C" void ShopSeries_copy(RecordGroup004ED504& destination, const RecordGroup004ED504& source)
{
    new (destination) RecordGroup004ED504(source);
}

extern "C" void ShopCategory_copy(RecordSet004ECD08& destination, const RecordSet004ECD08& source)
{
    new (destination) RecordSet004ECD08(source);
}
