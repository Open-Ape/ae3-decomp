#include "common.h"
#include "m2c_macros.h"

M2C_UNK FilmList_markAllEmpty(void *);
void **operator_new(M2C_UNK);
s32 operator_newArray(M2C_UNK);

/* Constructor copy for derived classes: gets memory for 44 film records of 256 bytes and one spare record, and marks
 * all as empty. */
void FilmList_construct_base(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = operator_newArray(0x2C00);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    FilmList_markAllEmpty(arg0);
    M2C_FIELD(arg0, void ***, 0x10) = operator_new(0x100);
}
