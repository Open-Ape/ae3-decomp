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

extern "C" void func_0027B50C(RecordVectors0051CAD4* group, const Record0051A594& record)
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

namespace std {
template<> void vector<Record004ED480>::_M_insert_aux(iterator, const Record004ED480&);
}

extern "C" void func_00228588(RecordGroup004ED504* group, const Record004ED480& record)
{
    group->entries.push_back(record);
}

typedef std::vector<Record005109E0, RecordAllocator<Record005109E0> > RecordVector;
namespace std {
template<> void RecordVector::_M_insert_aux(iterator, const Record005109E0&);
}

struct Records002666CC {
    char prefix[0x4c];
    RecordVector entries;
};
extern "C" Records002666CC* D_006496D8;
extern "C" void func_002666CC(const Record005109E0& record)
{
    D_006496D8->entries.push_back(record);
}
