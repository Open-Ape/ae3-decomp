/* matching device: -fno-exceptions -fforce-addr -mno-check-zero-division */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <deque>

// The 512-byte deque buffer holds eight records.
struct Record005F6BF8 { float lanes[16]; } __attribute__((aligned(16)));

namespace std {
typedef deque<Record005F6BF8> RecordDeque;
typedef _Deque_alloc_base<Record005F6BF8, allocator<Record005F6BF8>, true> RecordStorage;

/* matching device: retail calls the allocator instead of expanding it. */
extern void* allocateNodeBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");
template<> inline Record005F6BF8* RecordStorage::_M_allocate_node()
{
    const size_t bytes = (512 / sizeof(Record005F6BF8)) * sizeof(Record005F6BF8);
    return static_cast<Record005F6BF8*>(allocateNodeBytes(bytes));
}

template void RecordDeque::_M_push_front_aux(const Record005F6BF8&);
}
