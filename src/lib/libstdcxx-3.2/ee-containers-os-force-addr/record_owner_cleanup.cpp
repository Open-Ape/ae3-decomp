/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_owners.h"

namespace std {
/* defined in another source */
extern template RecordPointers::~vector();
}

extern "C" void func_0051C784(RecordCollections0051C784*);
extern "C" void func_0027F384(RecordOwner0027F67C* owner)
{
    func_0051C784(owner->pointers);
    delete owner->pointers;
    delete owner->collection;
    delete owner->member2c;
    delete owner->member30;
    delete owner->member48;
    delete owner->member50;
    delete owner->member4c;
    delete owner->records;
}

extern "C" void func_0027AE00(Record0051A594*);
extern "C" void func_0027B61C(RecordTree0051CA54*, Record0051A594*);
extern "C" void func_0027BB98(RecordTree0051CA54*);
extern "C" void func_0027BCB8(RecordTree0051CA54*);
extern "C" void func_0027BF58(RecordVectors0051CAD4* group)
{
    delete group->tree;
    group->tree = new RecordTree0051CA54;
    for (unsigned i = 0; i < group->records0051A594.size(); ++i) {
        func_0027AE00(&group->records0051A594[i]);
        func_0027B61C(group->tree, &group->records0051A594[i]);
    }
    func_0027BB98(group->tree);
    func_0027BCB8(group->tree);
}
