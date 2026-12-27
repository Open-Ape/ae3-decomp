#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_setNext(void *, M2C_UNK *);
void *operator_new(M2C_UNK);
void CinemaState_construct(void *arg0);
extern void *D_006A5A98;

/* Ends a memory card job without failure: the film mode continues with the step that the caller gave for success. */
void FilmSave_succeed(M2C_UNK **arg0) {
    void *temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    CinemaState_setNext(D_006A5A98, *arg0);
}
