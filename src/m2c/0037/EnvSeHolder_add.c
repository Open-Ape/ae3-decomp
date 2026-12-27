#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnvSe_placeAndStart(void *);
M2C_UNK vector_insert_EnvSe(void *, void *, void *);

/* Adds a sound of the surroundings to the holder and starts its interval. */
void EnvSeHolder_add(void **arg0, void *source) {
    s128 copy[7];
    void *buffer;
    void *next;

    copy[0] = M2C_FIELD(source, s128 *, 0);
    copy[1] = M2C_FIELD(source, s128 *, 0x10);
    copy[2] = M2C_FIELD(source, s128 *, 0x20);
    copy[3] = M2C_FIELD(source, s128 *, 0x30);
    copy[4] = M2C_FIELD(source, s128 *, 0x40);
    copy[5] = M2C_FIELD(source, s128 *, 0x50);
    copy[6] = M2C_FIELD(source, s128 *, 0x60);
    EnvSe_placeAndStart(copy);
    buffer = *arg0;
    next = M2C_FIELD(buffer, void **, 4);
    if (next != M2C_FIELD(buffer, void **, 8)) {
        if (next != NULL) {
            M2C_FIELD(next, s128 *, 0) = copy[0];
            M2C_FIELD(next, s128 *, 0x10) = copy[1];
            M2C_FIELD(next, s128 *, 0x20) = copy[2];
            M2C_FIELD(next, s128 *, 0x30) = copy[3];
            M2C_FIELD(next, s128 *, 0x40) = copy[4];
            M2C_FIELD(next, s128 *, 0x50) = copy[5];
            M2C_FIELD(next, s128 *, 0x60) = copy[6];
        }
        M2C_FIELD(buffer, void **, 4) = (void *) (next + 0x70);
    } else {
        vector_insert_EnvSe(buffer, next, copy);
    }
}
