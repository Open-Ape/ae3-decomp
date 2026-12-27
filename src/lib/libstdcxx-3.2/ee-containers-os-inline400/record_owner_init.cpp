/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 */
#include "record_vector_owners.h"

namespace std {
/* defined in another source */
extern template RecordPointers::vector(const allocator_type&);
extern template allocator<Record002678C4*>::~allocator() throw();
}

#define AE3_RECORD_OWNER_INIT Scene_construct_base
#include "record_owner_init.inc"
