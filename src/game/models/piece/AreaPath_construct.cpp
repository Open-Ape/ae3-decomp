/*
 * The constructor of AreaPath (area_path.h): the whole search for a way. It belongs into piece.cpp.
 * matching device: -fforce-addr for the order of the instructions in retail.
 */
#include "game/models/area_path.h"

AreaPath::AreaPath(Area *start, u128 position, AreaGroup *group, u128 point, s32 mode, f32 radius)
    : count(0), entries(new AreaPathEntry[256])
{
    this->group = group;
    s32 end;
    bool startsInside = true;
    if (group)
        startsInside = NavRange_contains(group, start) != 0;
    if (startsInside) {
        AreaPath_collect(this, start, position, true, false, radius);
        AreaPath_link(this);
        AreaPath_search(this);
        end = -1;
        switch (mode) {
        case AREA_PATH_AWAY:
            end = AreaPath_findFarthest(this, point);
            break;
        case AREA_PATH_TOWARD:
            end = AreaPath_findNearest(this, point);
            break;
        }
    } else {
        /* Back into the group. */
        Area *nearest = NavRange_findNearest(this->group, position);
        AreaPath_collect(this, start, position, false, false, radius);
        AreaPath_link(this);
        AreaPath_search(this);
        end = AreaPath_findNearest(this, (u128)NavTriangle_getCentre(nearest));
    }
    AreaPath_keep(this, end);
    delete[] entries;
}
