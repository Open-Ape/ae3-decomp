#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern f32 game_pictureTime;

/* Each guide update subtracts the elapsed frame time from its countdown without clamping the result. */
void GroundMoveGuide_update(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) - game_pictureTime);
}
