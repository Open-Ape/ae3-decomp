#include "common.h"
#include "m2c_macros.h"

void EntityTable_clearRunsAlways(u8 *object) {
    void **end;
    void **cursor;
    void *entry;

    cursor = (void **)(object + 8);
    end = (void **)(object + 0x408);
    if (cursor != end) {
        do {
            entry = *cursor;
            cursor += 1;
            if ((entry != NULL) && (M2C_FIELD(entry, u8 *, 0x50) != 0)) {
                M2C_FIELD(entry, u8 *, 0x50) = 0U;
            }
        } while (cursor != end);
    }
}
