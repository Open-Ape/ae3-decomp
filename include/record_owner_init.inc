// Both retail entry points initialize the same record owner.
#include "record_vector_owners.h"

extern "C" void AE3_RECORD_OWNER_INIT(RecordOwner0027F67C* owner, const TreeQuad* name)
{
    owner->field58 = -1;
    owner->name[0] = name[0];
    owner->name[1] = name[1];
    owner->field20 = 0;
    owner->member48 = 0;
    owner->member4c = 0;
    owner->pointers = new RecordCollections0051C784;
    owner->collection = new RecordVectors0051CAD4;
    owner->member2c = new RecordSub0026C944;
    owner->member30 = new RecordSub00279118;
    owner->member50 = new RecordSub0027EE78(owner);
    owner->records = new LargeRecords;
    owner->color[0] = 128;
    owner->color[1] = 128;
    owner->color[2] = 128;
    owner->color[3] = 128;
    owner->enabled = true;
    owner->field38 = 0;
    owner->field3c = 0;
    owner->field40 = 0;
}
