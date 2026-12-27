/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_owners.h"

namespace std {
/* defined in another source */
extern template RecordPointers::~vector();
}

extern "C" void SceneModels_deleteAll(RecordCollections0051C784*);
extern "C" void Scene_destruct_base(RecordOwner0027F67C* owner)
{
    SceneModels_deleteAll(owner->pointers);
    delete owner->pointers;
    delete owner->collection;
    delete owner->member2c;
    delete owner->member30;
    delete owner->member48;
    delete owner->member50;
    delete owner->member4c;
    delete owner->records;
}

extern "C" void LightRegion_updateBounds(Record0051A594*);
extern "C" void LightTree_addRegion(RecordTree0051CA54*, Record0051A594*);
extern "C" void LightTree_fitToRegions(RecordTree0051CA54*);
extern "C" void LightTree_split(RecordTree0051CA54*);
extern "C" void LightManager_buildTree(RecordVectors0051CAD4* group)
{
    delete group->tree;
    group->tree = new RecordTree0051CA54;
    for (unsigned i = 0; i < group->records0051A594.size(); ++i) {
        LightRegion_updateBounds(&group->records0051A594[i]);
        LightTree_addRegion(group->tree, &group->records0051A594[i]);
    }
    LightTree_fitToRegions(group->tree);
    LightTree_split(group->tree);
}
