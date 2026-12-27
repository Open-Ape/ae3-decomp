/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 -fno-implicit-inline-templates */
#include "record_vector_groups.h"

struct Record002678C4;
struct Member0051B638;
struct Record0051B7FC;

namespace std {
template<> _Vector_base<Record002678C4*, allocator<Record002678C4*> >::_Vector_base(const allocator_type&);
template<> vector<Member0051B638*>::vector(const allocator_type&);
template<> vector<Record0051B7FC>::vector(const allocator_type&);
}

#define AE3_RECORD_OWNER_INIT Scene_construct
#include "record_owner_init.inc"
