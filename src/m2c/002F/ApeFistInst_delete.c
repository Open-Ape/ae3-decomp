#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK TaskList_destruct_base(M2C_UNK (***)(M2C_UNK));
M2C_UNK spriteLayers_delete();
M2C_UNK GameLayoutSet_destruct(M2C_UNK (***)(M2C_UNK));
M2C_UNK GameLayoutSet_clear(M2C_UNK (***)(M2C_UNK));
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK operator_delete(M2C_UNK (***)(M2C_UNK));
extern s32 ApeFistInst_vtable;

typedef struct {
    void *vt;
    u8 pad[0x234];
    u8 sub[0x528];
    s32 h;
} T2F;

static inline __attribute__((always_inline)) void destroy(T2F *arg0, int release) {
    arg0->vt = &ApeFistInst_vtable;
    if (SHandle_isAlive(arg0->h) & 0xFF) {
        CTask_kill(SHandle_h2p(arg0->h));
    }
    GameLayoutSet_clear(arg0->sub);
    spriteLayers_delete(3);
    GameLayoutSet_destruct(arg0->sub);
    TaskList_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
}

/* Removes the text, layouts and sprite layer of the Ape Fist instructions. Copy for derived classes. */
void ApeFistInst_destruct_base(T2F *arg0) {
    destroy(arg0, 0);
}

/* Removes the text, layouts and sprite layer of the Ape Fist instructions. */
void ApeFistInst_destruct(T2F *arg0) {
    destroy(arg0, 0);
}

/* Removes the Ape Fist instruction screen and frees its memory. */
void ApeFistInst_delete(T2F *arg0) {
    destroy(arg0, 1);
}
