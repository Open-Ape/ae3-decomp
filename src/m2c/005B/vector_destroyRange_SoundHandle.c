#include "common.h"



/* Library code: would destroy the handles in the list of sound effects; handles need nothing, so the loop is empty. */
void vector_destroyRange_SoundHandle(s32 *first, s32 *last) {
    for (; first != last; ++first) {
    }
}
