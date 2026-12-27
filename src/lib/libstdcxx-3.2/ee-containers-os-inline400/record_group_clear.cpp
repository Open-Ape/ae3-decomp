/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 */
#include "record_vector_owners.h"

/* Empties every record list of the group and frees the tree built over the last one. */
extern "C" void LightManager_clear(RecordVectors0051CAD4* group)
{
    group->records0051A980.clear();
    group->records0051AC10.clear();
    group->records0051B10C.clear();
    group->records0051AEA0.clear();
    group->records0051B398.clear();
    group->records0051A594.clear();
    delete group->tree;
    group->tree = 0;
}
