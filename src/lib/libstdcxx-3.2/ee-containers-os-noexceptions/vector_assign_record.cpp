/* matching device: -fno-exceptions */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record004ED480 { unsigned words[11]; };

namespace std {
typedef vector<Record004ED480> RecordVector;
typedef _Vector_alloc_base<Record004ED480, allocator<Record004ED480>, true> RecordStorage;

// This allocator specialization calls the out-of-line malloc allocator for nonempty ranges.
extern void* allocateRecordBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");

template<> inline Record004ED480* RecordStorage::_M_allocate(size_t count)
{
    return count ? static_cast<Record004ED480*>(allocateRecordBytes(count * sizeof(Record004ED480))) : 0;
}

template RecordVector& RecordVector::operator=(const RecordVector&);
}
