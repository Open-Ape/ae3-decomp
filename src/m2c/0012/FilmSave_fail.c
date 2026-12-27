#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_setNext(void *, M2C_UNK *);
void *operator_new(M2C_UNK);
void CinemaState_construct(void *arg0);
extern void *D_006A5A98;

/* Ends a memory card job that failed or was refused: the film mode continues with the step that the caller gave for
 * failure. */
void FilmSave_fail(void *arg0) {
    void *temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    CinemaState_setNext(D_006A5A98, M2C_FIELD(arg0, M2C_UNK **, 4));
}
