#include "common.h"
#include "m2c_macros.h"

void vu0_copyVector(s128 *, const s128 *);
void I3dCurve_getVector(void *, s128 *, f32);

/* Returns a vector of a model file at a time, for example colours and offsets of a texture layer: from its curve or
 * its fixed value. */
void I3dAnimatedVector_getValueAt(void *source, s128 *out, f32 position)
{
    void *track = *M2C_FIELD(source, void ***, 8);
    if (track == NULL) {
        vu0_copyVector(out, M2C_FIELD(source, s128 **, 0));
    } else {
        I3dCurve_getVector(track, out, position);
    }
}
