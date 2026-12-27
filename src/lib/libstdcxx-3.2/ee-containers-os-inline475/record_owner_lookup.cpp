/* matching device: -fno-exceptions -fforce-addr -finline-limit=475 */
#include "record_vector_owners.h"

extern "C" RecordBase0051C52C* Scene_getLight(RecordOwner0027F67C* owner, int id)
{
    switch (id & 0xf000) {
    case 0x1000:
        return &owner->collection->records0051AEA0[id & 0xfff];
    case 0x2000:
        return &owner->collection->records0051A980[id & 0xfff];
    case 0x3000:
        return &owner->collection->records0051AC10[id & 0xfff];
    case 0x4000:
        return &owner->collection->records0051B10C[id & 0xfff];
    case 0x5000:
        return &owner->collection->records0051B398[id & 0xfff];
    default:
        return 0;
    }
}
