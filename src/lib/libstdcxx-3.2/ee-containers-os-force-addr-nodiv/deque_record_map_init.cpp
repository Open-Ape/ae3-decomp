/* matching device: -fno-exceptions -fforce-addr -mno-check-zero-division */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <deque>

// The 512-byte deque buffer holds eight 64-byte records or four 112-byte records.
struct Record005F2354 { unsigned words[16]; };
struct Record0050CC08 { unsigned words[28]; };

namespace std {
typedef _Deque_base<Record005F2354, allocator<Record005F2354> > SmallRecordBase;
typedef _Deque_base<Record0050CC08, allocator<Record0050CC08> > LargeRecordBase;
template<> void SmallRecordBase::_M_create_nodes(Record005F2354**, Record005F2354**);
template<> void LargeRecordBase::_M_create_nodes(Record0050CC08**, Record0050CC08**);
template void SmallRecordBase::_M_initialize_map(size_t);
template void LargeRecordBase::_M_initialize_map(size_t);
}
