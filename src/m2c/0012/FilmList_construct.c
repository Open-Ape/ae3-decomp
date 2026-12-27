#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);
s32 operator_newArray(M2C_UNK);
void FilmList_markAllEmpty(void *arg0);

/* Gets memory for 44 film records of 256 bytes and one spare record, and marks all records as empty; called when the
 * film mode starts. */
void FilmList_construct(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = operator_newArray(0x2C00);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    FilmList_markAllEmpty(arg0);
    M2C_FIELD(arg0, void **, 0x10) = operator_new(0x100);
}
