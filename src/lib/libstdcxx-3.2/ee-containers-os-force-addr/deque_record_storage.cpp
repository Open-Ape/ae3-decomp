/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <deque>

struct Record0050D4FC { unsigned words[28]; } __attribute__((aligned(16)));
struct Record005F6BF8 { float lanes[16]; } __attribute__((aligned(16)));

namespace std {
typedef deque<Record0050D4FC> LargeDeque;
typedef deque<Record005F6BF8> SmallDeque;

// Each map slot points to a buffer of deque elements.
typedef Record0050D4FC** LargeMap;
typedef Record005F6BF8** SmallMap;
template<> LargeMap copy_backward(LargeMap, LargeMap, LargeMap);
template<> SmallMap copy_backward(SmallMap, SmallMap, SmallMap);

template<> inline size_t SmallDeque::iterator::_S_buffer_size() { return 512 / sizeof(Record005F6BF8); }
template<> void LargeDeque::iterator::_M_set_node(LargeMap);

template void LargeDeque::_M_reallocate_map(size_t, bool);
/* defined in another source */
extern template void SmallDeque::_M_reallocate_map(size_t, bool);

typedef _Deque_alloc_base<Record0050D4FC, allocator<Record0050D4FC>, true> LargeStorage;
extern void* allocateNodeBytes(size_t) __asm__("_ZNSt23__malloc_alloc_templateILi0EE8allocateEj");

template<> inline Record0050D4FC* LargeStorage::_M_allocate_node()
{
    const size_t bytes = (512 / sizeof(Record0050D4FC)) * sizeof(Record0050D4FC);
    return static_cast<Record0050D4FC*>(allocateNodeBytes(bytes));
}

template void LargeDeque::_M_push_back_aux(const Record0050D4FC&);
template<> void SmallDeque::_M_push_front_aux(const Record005F6BF8&);
template void LargeDeque::push_back(const Record0050D4FC&);
template void SmallDeque::push_front(const Record005F6BF8&);
}
