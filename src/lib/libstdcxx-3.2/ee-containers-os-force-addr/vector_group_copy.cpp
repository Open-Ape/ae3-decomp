/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_groups.h"

namespace std {
typedef allocator<Record004ED480> RecordAllocator;
typedef _Vector_base<Record004ED480, RecordAllocator> RecordBase;
typedef vector<Record004ED480> RecordVector;
typedef vector<RecordGroup004ED504> GroupVector;
typedef allocator<RecordGroup004ED504> GroupAllocator;
typedef _Vector_base<RecordGroup004ED504, GroupAllocator> GroupBase;
typedef _Vector_alloc_base<RecordGroup004ED504, GroupAllocator, true> GroupStorage;
typedef __simple_alloc<Record004ED480, __malloc_alloc_template<0> > RecordStorageAllocator;

// The nested copy constructor calls these three instantiations out of line.
template<> RecordBase::_Vector_base(size_t, const RecordAllocator&);
template<> RecordAllocator::~allocator() throw();
template<> Record004ED480* __uninitialized_copy_aux(
    RecordVector::const_iterator, RecordVector::const_iterator, Record004ED480*, __false_type);

template<> void __destroy_aux(Record004ED480*, Record004ED480*, __false_type);
template<> void RecordStorageAllocator::deallocate(Record004ED480*, size_t);

template<> void _Destroy(RecordGroup004ED504* group)
{
    group->~RecordGroup004ED504();
}

extern void* allocateGroupBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");

template<> inline RecordGroup004ED504* GroupStorage::_M_allocate(size_t count)
{
    return count ? static_cast<RecordGroup004ED504*>(allocateGroupBytes(count * sizeof(RecordGroup004ED504))) : 0;
}

template GroupVector& GroupVector::operator=(const GroupVector&);
template GroupVector::iterator __uninitialized_copy_aux(
    GroupVector::iterator, GroupVector::iterator, GroupVector::iterator, __false_type);
template RecordGroup004ED504* __uninitialized_copy_aux(
    GroupVector::const_iterator, GroupVector::const_iterator, RecordGroup004ED504*, __false_type);
template RecordGroup004ED504* __copy(
    const RecordGroup004ED504*, const RecordGroup004ED504*, RecordGroup004ED504*, random_access_iterator_tag);

template<> GroupBase::_Vector_base(size_t, const GroupAllocator&);
template<> GroupAllocator::~allocator() throw();
typedef vector<RecordSet004ECD08> SetVector;
template SetVector::iterator __uninitialized_copy_aux(
    SetVector::iterator, SetVector::iterator, SetVector::iterator, __false_type);
}
