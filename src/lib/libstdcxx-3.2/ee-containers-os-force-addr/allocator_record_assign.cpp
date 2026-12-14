/* matching device: -fno-exceptions -fforce-addr */
#include "allocator_vector_records.h"

namespace std {
typedef Record00510FE0 R;
typedef AllocatorRecordVector V;
/* defined in another source */
extern template R* __copy(const R*, const R*, R*, random_access_iterator_tag);
template V& V::operator=(const V&);
template R* __uninitialized_copy_aux(V::const_iterator, V::const_iterator, R*, __false_type);
}
