/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_owners.h"

namespace std {
template<> void __simple_alloc<Record0051A594*, __malloc_alloc_template<0> >::deallocate(
    Record0051A594**, size_t);
}

RecordTree0051CA54::~RecordTree0051CA54()
{
    for (int i = 0; i < 8; ++i) {
        delete children[i];
    }
}

extern "C" void Model_clear(Record002678C4*);

extern "C" void SceneModels_deleteAll(RecordCollections0051C784* records)
{
    for (RecordPointers::iterator it = records->first.begin(); it != records->first.end(); ++it) {
        Model_clear(*it);
        delete *it;
    }
    for (RecordPointers::iterator it = records->second.begin(); it != records->second.end(); ++it) {
        Model_clear(*it);
        delete *it;
    }
}
