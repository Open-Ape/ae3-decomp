// Each translation unit instantiates insertion for one level of the nested vectors.
namespace std {
typedef allocator<NestedElement> NestedAllocator;
typedef vector<NestedElement> NestedVector;
typedef _Vector_alloc_base<NestedElement, NestedAllocator, true> NestedStorage;
typedef _Vector_base<NestedElement, NestedAllocator> NestedBase;
typedef vector<OuterElement> OuterVector;

template<> NestedAllocator::~allocator() throw();
template<> NestedElement* __uninitialized_copy_aux(
    NestedVector::const_iterator, NestedVector::const_iterator, NestedElement*, __false_type);
template<> NestedStorage::_Vector_alloc_base(const NestedAllocator&);
extern void* allocateNestedBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");

template<> inline NestedElement* NestedStorage::_M_allocate(size_t count)
{
    return count ? static_cast<NestedElement*>(allocateNestedBytes(count * sizeof(NestedElement))) : 0;
}

template<> void __destroy_aux(NestedElement*, NestedElement*, __false_type);
template<> NestedBase::~_Vector_base();
template<> void _Destroy(OuterElement*);
template<> OuterVector::iterator __uninitialized_copy_aux(
    OuterVector::iterator, OuterVector::iterator, OuterVector::iterator, __false_type);

// The non-inlined constructor is emitted elsewhere with the allocator inlined.
extern template NestedBase::_Vector_base(size_t, const NestedAllocator&);
template void OuterVector::_M_insert_aux(iterator, const OuterElement&);
}
