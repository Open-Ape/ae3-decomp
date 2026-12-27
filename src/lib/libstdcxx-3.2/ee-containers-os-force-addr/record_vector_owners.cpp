/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_owners.h"

RecordVectors0051CAD4::RecordVectors0051CAD4() : tree(0)
{
    records0051A980.reserve(8);
    records0051AC10.reserve(8);
    records0051B10C.reserve(8);
    records0051AEA0.reserve(4);
    records0051B398.reserve(4);
}

extern "C" void LightManager_addRegion(RecordVectors0051CAD4* group, const Record0051A594& record)
{
    for (unsigned i = 0; i < group->records0051A594.size(); ++i) {
        Record0051A594& entry = group->records0051A594[i];
        if (entry.lanes[7].lanes[1] == record.lanes[7].lanes[1] && entry.lanes[7].lanes[0] == ~0u) {
            entry = record;
            return;
        }
    }
    group->records0051A594.push_back(record);
}

