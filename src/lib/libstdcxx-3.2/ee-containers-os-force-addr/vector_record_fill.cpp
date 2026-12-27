/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record0049F284 { unsigned char bytes[4]; };
struct SavedLight { float lanes[12]; } __attribute__((aligned(16)));
struct Record00619970 { float lanes[8]; } __attribute__((aligned(16)));

namespace std {
typedef vector<Record0049F284> PackedVector;
typedef vector<SavedLight> LargeVector;
typedef vector<Record00619970> SmallVector;

template<> void _Destroy(Record0049F284*);
extern template PackedVector::iterator __uninitialized_copy_aux(
    PackedVector::iterator, PackedVector::iterator, PackedVector::iterator, __false_type);
template void PackedVector::_M_insert_aux(iterator, const Record0049F284&);

template<> SavedLight* __copy_backward(
    SavedLight*, SavedLight*, SavedLight*, random_access_iterator_tag);
template<> void __destroy_aux(SavedLight*, SavedLight*, __false_type);
template void LargeVector::_M_fill_insert(iterator, size_t, const SavedLight&);

template void SmallVector::_M_fill_insert(iterator, size_t, const Record00619970&);
template<> Record00619970* __copy(
    Record00619970*, Record00619970*, Record00619970*, random_access_iterator_tag);
/* defined in another source */
extern template void __destroy_aux(SmallVector::iterator, SmallVector::iterator, __false_type);
template void SmallVector::resize(size_t, const Record00619970&);

extern template SavedLight* __uninitialized_copy_aux(
    SavedLight*, SavedLight*, SavedLight*, __false_type);
extern template Record00619970* __uninitialized_copy_aux(
    Record00619970*, Record00619970*, Record00619970*, __false_type);

template Record0049F284* __copy(
    Record0049F284*, Record0049F284*, Record0049F284*, random_access_iterator_tag);
template PackedVector::iterator PackedVector::erase(iterator, iterator);
}
