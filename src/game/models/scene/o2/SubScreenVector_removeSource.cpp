/*
 * Takes a small screen out of the list of a scene.
 */

#include "game/models/scene.h"

extern "C" {
void subScreen_forgetTarget(SubScreenSource *source);
SubScreen *SubScreenVector_erase(SceneVector<SubScreen> *self, SubScreen *place);
}

/* Removes the small screen with this source, if it is in the list. */
extern "C" void SubScreenVector_removeSource(SceneVector<SubScreen> *self, SubScreenSource *source)
{
    subScreen_forgetTarget(source);
    SceneVector<SubScreen>::Place end = self->end();
    for (SceneVector<SubScreen>::Place place = self->begin(); place != end; place++) {
        if ((*place).source == source) {
            SubScreenVector_erase(self, place.place);
            return;
        }
    }
    /* matching device: keeps the end in a register until here. */
    asm("" : "+r"(end));
}
